#ifndef WINDOWLIB_THIS_COMPONENT_H_
#define WINDOWLIB_THIS_COMPONENT_H_

#include <cstdint>

struct HINSTANCE__;

struct ThisComponent
{
    class Instance
    {
    private:
        std::uintptr_t instance_ = 0;

    public:
        explicit Instance(auto *instance) : instance_(reinterpret_cast<std::uintptr_t>(instance)) {}
        
        operator HINSTANCE__ *() const noexcept {
            return reinterpret_cast<HINSTANCE__ *>(instance_);
        }
    };

    static Instance GetInstance();
};

#endif /* WINDOWLIB_THIS_COMPONENT_H_ */
