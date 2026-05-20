#include "reactor/event_loop.h"

#include "reactor/channel.h"
#include "reactor/epoll_poller.h"

#include <stdexcept>

namespace reactor {

EventLoop::EventLoop()
    : looping_(false),
      quit_(false),
      threadId_(std::this_thread::get_id()),
      poller_(std::make_unique<EpollPoller>(this)) {}

EventLoop::~EventLoop() = default;

void EventLoop::loop() {
    assertInLoopThread();
    looping_ = true;
    quit_ = false;

    while (!quit_) {
        activeChannels_.clear();
        poller_->poll(10000, &activeChannels_);
        for (Channel* channel : activeChannels_) {
            channel->handleEvent();
        }
    }

    looping_ = false;
}

void EventLoop::quit() {
    quit_ = true;
}

void EventLoop::updateChannel(Channel* channel) {
    assertInLoopThread();
    poller_->updateChannel(channel);
}

void EventLoop::removeChannel(Channel* channel) {
    assertInLoopThread();
    poller_->removeChannel(channel);
}

void EventLoop::assertInLoopThread() const {
    if (!isInLoopThread()) {
        throw std::runtime_error("EventLoop used from a different thread");
    }
}

}  // namespace reactor
