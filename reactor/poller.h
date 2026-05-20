#ifndef REACTOR_POLLER_H
#define REACTOR_POLLER_H

#include "reactor/noncopyable.h"

#include <vector>

namespace reactor {

class Channel;
class EventLoop;

class Poller : Noncopyable {
public:
    using ChannelList = std::vector<Channel*>;

    explicit Poller(EventLoop* loop);
    virtual ~Poller() = default;

    virtual void poll(int timeoutMs, ChannelList* activeChannels) = 0;
    virtual void updateChannel(Channel* channel) = 0;
    virtual void removeChannel(Channel* channel) = 0;

protected:
    EventLoop* ownerLoop() { return ownerLoop_; }

private:
    EventLoop* ownerLoop_;
};

}  // namespace reactor

#endif
