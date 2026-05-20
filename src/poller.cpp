#include "reactor/poller.h"

namespace reactor {

Poller::Poller(EventLoop* loop) : ownerLoop_(loop) {}

}  // namespace reactor
