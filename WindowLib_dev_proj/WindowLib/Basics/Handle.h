#ifndef WINDOWLIB_HANDLE_H_
#define WINDOWLIB_HANDLE_H_

#include <cstdint>

class Handle
{
private:
    std::intptr_t handle_ = 0ll;

public:
    Handle() = default;
    explicit Handle(auto handle) : handle_(static_cast<std::intptr_t>(handle)) {}
    explicit Handle(auto *handle) : handle_(reinterpret_cast<std::intptr_t>(handle)) {}

    explicit operator bool() const { return handle_; }
    bool operator==(const Handle &) const = default;

    template <class T = std::intptr_t>
    operator T() const { return static_cast<T>(handle_); }

    template <class T = void>
    operator T *() const { return reinterpret_cast<T *>(handle_); }

    std::int64_t LoadUserData() const;
    bool StoreUserData(std::int64_t data);
};

struct No_CopyMove_Trait
{
    No_CopyMove_Trait &operator=(No_CopyMove_Trait &&) noexcept = delete;

protected:
    No_CopyMove_Trait() = default;
};

struct HandleOwner : No_CopyMove_Trait
{
    auto GetHandle() const { return handle_; }

    explicit operator bool() const { return bool(handle_); }

protected:
    Handle handle_;

    HandleOwner() = default;
};

#endif /* WINDOWLIB_HANDLE_H_ */
