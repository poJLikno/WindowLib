#ifndef WINDOWLIB_EVENT_HANDLER_H_
#define WINDOWLIB_EVENT_HANDLER_H_

#include <cstdint>
#include <memory>
#include <vector>
#include <utility>
#include <optional>
#include <functional>

#include "Handle.h"

struct EventHandler
{
    virtual ~EventHandler() noexcept = default;

    virtual bool Check(Handle, std::uint32_t, std::uint64_t, std::int64_t) = 0;
    virtual void Action() = 0;
    virtual std::optional<std::int64_t> ReturnValue() = 0;

protected:
    EventHandler() = default;
};

struct EventHandlerManager : No_CopyMove_Trait
{
    auto &GetEventHandlers() { return event_handlers_; }

    template <class T, class...ArgTs>
    void AddEventHandler(ArgTs&&...handler_args) { event_handlers_.push_back(std::make_unique<T>(std::forward<ArgTs>(handler_args)...)); }

protected:
    std::vector<std::unique_ptr<EventHandler>> event_handlers_;

    EventHandlerManager() = default;
};

namespace GenericEvent
{

struct OnParentResize : EventHandler
{
    template <class T>
    OnParentResize(T &&action) : action_(std::forward<T>(action)) {}

    bool Check(Handle handle, std::uint32_t message, std::uint64_t wparam, std::int64_t lparam) override;
    void Action() override { action_(); }
    constexpr std::optional<std::int64_t> ReturnValue() override { return std::nullopt; }

private:
    std::function<void()> action_;
};

};

#endif /* WINDOWLIB_EVENT_HANDLER_H_ */
