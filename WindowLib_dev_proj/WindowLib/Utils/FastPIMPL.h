#ifndef FAST_PIMPL_H_
#define FAST_PIMPL_H_

#include <new>
#include <cstddef>
#include <utility>

template <class Impl, std::size_t ImplAlign = alignof(Impl), std::size_t ImplSize = sizeof(Impl)>
class FastPIMPL
{
private:
    alignas(ImplAlign) char mem_[ImplSize] = { 0 };
    bool valid_ = false;

public:
    FastPIMPL() = default;

    template <class...Ts>
    explicit FastPIMPL(Ts&&...args)
    {
        create(std::forward<Ts>(args)...);
    }

    ~FastPIMPL() noexcept
    {
        destroy();
    }

    FastPIMPL &operator=(FastPIMPL &&obj) noexcept = delete;/* No copy/move */

    /* -- * -- */

    template <class...Ts>
    void create(Ts&&...args)
    {
        destroy();

        new(mem_) Impl(std::forward<Ts>(args)...);
        valid_ = true;
    }

    void destroy() noexcept
    {
        static_assert(alignof(Impl) == ImplAlign, "Not equal ImplAlign!");
        static_assert(sizeof(Impl) == ImplSize, "Not equal ImplSize!");

        if (valid_)
        {
            get()->~Impl();
            valid_ = false;
        }
    }

    bool is_valid() const noexcept { return valid_; }
    explicit operator bool() const noexcept { return is_valid(); }

    Impl *get() noexcept { return valid_ ? reinterpret_cast<Impl *>(mem_) : nullptr; }
    Impl *operator->() noexcept { return get(); }

    /* UB if invalid */
    Impl &operator*() noexcept { return *reinterpret_cast<Impl *>(mem_); }

    /* -- * -- */
    /*const version*/
    const Impl *get() const noexcept { return valid_ ? reinterpret_cast<const Impl *>(mem_) : nullptr; }
    const Impl *operator->() const noexcept { return get(); }

    /* UB if invalid */
    const Impl &operator*() const noexcept { return *reinterpret_cast<const Impl *>(mem_); }
};

#endif /* FAST_PIMPL_H_ */
