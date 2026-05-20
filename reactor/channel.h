#ifndef REACTOR_CHANNEL_H
#define REACTOR_CHANNEL_H

#include "reactor/noncopyable.h"

#include <cstdint>
#include <functional>

namespace reactor {

class EventLoop;

class Channel : Noncopyable {
public:
    using EventCallback = std::function<void()>;

    Channel(EventLoop* loop, int fd);
    ~Channel();

    void handleEvent();

    void setReadCallback(EventCallback cb) { readCallback_ = std::move(cb); }
    void setWriteCallback(EventCallback cb) { writeCallback_ = std::move(cb); }
    void setCloseCallback(EventCallback cb) { closeCallback_ = std::move(cb); }
    void setErrorCallback(EventCallback cb) { errorCallback_ = std::move(cb); }

    void enableReading();
    void disableReading();
    void enableWriting();
    void disableWriting();
    void disableAll();

    bool isNoneEvent() const { return events_ == kNoneEvent; }
    bool isWriting() const { return (events_ & kWriteEvent) != 0; }
    bool isReading() const { return (events_ & kReadEvent) != 0; }

    int fd() const { return fd_; }
    uint32_t events() const { return events_; }
    void set_revents(uint32_t revents) { revents_ = revents; }

    int index() const { return index_; }
    void set_index(int index) { index_ = index; }

    EventLoop* ownerLoop() { return loop_; }
    void remove();

private:
    void update();

    static constexpr uint32_t kNoneEvent = 0;
    static constexpr uint32_t kReadEvent = 0x01;
    static constexpr uint32_t kWriteEvent = 0x04;

    EventLoop* loop_;
    const int fd_;
    uint32_t events_;
    uint32_t revents_;
    int index_;

    EventCallback readCallback_;
    EventCallback writeCallback_;
    EventCallback closeCallback_;
    EventCallback errorCallback_;
};

}  // namespace reactor

#endif
