#ifndef REACTOR_EPOLL_POLLER_H
#define REACTOR_EPOLL_POLLER_H

#include "reactor/poller.h"

#include <sys/epoll.h>

#include <unordered_map>
#include <vector>

namespace reactor {

class EpollPoller : public Poller {
public:
    explicit EpollPoller(EventLoop* loop);
    ~EpollPoller() override;

    void poll(int timeoutMs, ChannelList* activeChannels) override;
    void updateChannel(Channel* channel) override;
    void removeChannel(Channel* channel) override;

private:
    static constexpr int kInitEventListSize = 16;
    static constexpr int kNew = -1;
    static constexpr int kAdded = 1;
    static constexpr int kDeleted = 2;

    using EventList = std::vector<epoll_event>;
    using ChannelMap = std::unordered_map<int, Channel*>;

    void fillActiveChannels(int numEvents, ChannelList* activeChannels) const;
    void update(int operation, Channel* channel);

    int epollfd_;
    EventList events_;
    ChannelMap channels_;
};

}  // namespace reactor

#endif
