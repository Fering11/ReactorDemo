#ifndef REACTOR_NONCOPYABLE_H
#define REACTOR_NONCOPYABLE_H

namespace reactor {

class Noncopyable {
protected:
    Noncopyable() = default;
    ~Noncopyable() = default;

    Noncopyable(const Noncopyable&) = delete;
    Noncopyable& operator=(const Noncopyable&) = delete;
};

}  // namespace reactor

#endif
