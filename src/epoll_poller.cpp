#include "reactor/epoll_poller.h"

#include "reactor/channel.h"

#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <stdexcept>

namespace reactor {

namespace {

int createEpollFd() {
    int epollfd = ::epoll_create1(EPOLL_CLOEXEC);
    if (epollfd < 0) {
        throw std::runtime_error(std::string("epoll_create1 failed: ") + std::strerror(errno));
    }
    return epollfd;
}

}  // namespace

EpollPoller::EpollPoller(EventLoop* loop)
    : Poller(loop),
      epollfd_(createEpollFd()),
      events_(kInitEventListSize) {}

EpollPoller::~EpollPoller() {
    ::close(epollfd_);
}

void EpollPoller::poll(int timeoutMs, ChannelList* activeChannels) {
    int numEvents = ::epoll_wait(
        epollfd_,
        events_.data(),
        static_cast<int>(events_.size()),
        timeoutMs);

    if (numEvents > 0) {
        fillActiveChannels(numEvents, activeChannels);
        if (static_cast<size_t>(numEvents) == events_.size()) {
            events_.resize(events_.size() * 2);
        }
        return;
    }

    if (numEvents < 0 && errno != EINTR) {
        throw std::runtime_error(std::string("epoll_wait failed: ") + std::strerror(errno));
    }
}

void EpollPoller::updateChannel(Channel* channel) {
    const int index = channel->index();
    const int fd = channel->fd();

    if (index == kNew) {
        if (!channel->isNoneEvent()) {
            channels_[fd] = channel;
            channel->set_index(kAdded);
            update(EPOLL_CTL_ADD, channel);
        }
        return;
    }

    if (index == kDeleted) {
        if (!channel->isNoneEvent()) {
            channel->set_index(kAdded);
            update(EPOLL_CTL_ADD, channel);
        }
        return;
    }

    if (channel->isNoneEvent()) {
        update(EPOLL_CTL_DEL, channel);
        channel->set_index(kDeleted);
    } else {
        update(EPOLL_CTL_MOD, channel);
    }
}

void EpollPoller::removeChannel(Channel* channel) {
    const int fd = channel->fd();
    channels_.erase(fd);

    if (channel->index() == kAdded) {
        update(EPOLL_CTL_DEL, channel);
    }
    channel->set_index(kNew);
}

void EpollPoller::fillActiveChannels(int numEvents, ChannelList* activeChannels) const {
    for (int i = 0; i < numEvents; ++i) {
        auto* channel = static_cast<Channel*>(events_[i].data.ptr);
        channel->set_revents(events_[i].events);
        activeChannels->push_back(channel);
    }
}

void EpollPoller::update(int operation, Channel* channel) {
    epoll_event event{};
    event.events = channel->events();
    event.data.ptr = channel;

    if (::epoll_ctl(epollfd_, operation, channel->fd(), &event) < 0) {
        throw std::runtime_error(std::string("epoll_ctl failed: ") + std::strerror(errno));
    }
}

}  // namespace reactor
