#ifndef SCOPE_GUARD_H_
#define SCOPE_GUARD_H_

#include <cstddef>

template <class T>
class ScopeGuard
{
private:
    T action_;
    bool is_active_;

public:
    ScopeGuard(T action, bool is_active = true) : action_(std::move(action)), is_active_(is_active) {}
    ~ScopeGuard() noexcept
    {
        if (is_active_) action_();
    }

    ScopeGuard &operator=(ScopeGuard &&) noexcept = delete;/* No copy/move */
    void *operator new(std::size_t) = delete;/* Stack-only class */

    bool is_active() const noexcept { return is_active_; }
    void release_guard() { is_active_ = false; }
    void activate_guard() { is_active_ = true; }
};

#endif /* SCOPE_GUARD_H_ */
