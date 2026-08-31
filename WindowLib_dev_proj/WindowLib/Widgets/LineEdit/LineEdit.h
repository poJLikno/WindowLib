#ifndef WINDOWLIB_LINE_EDIT_H_
#define WINDOWLIB_LINE_EDIT_H_

#include <variant>

#include "../Widget.h"

struct Edit : Widget
{
    struct AlignLeft { bool auto_h_scroll = true; };
    struct AlignCenter {};
    struct AlignRight {};

    enum class TextCase : std::uint8_t { Mixed, Lower, Upper };

    /* End pos isn't included in selection */
    void SelectText(int beg, int end) const;
    void SelectAllText() const;

    /* Event handlers */
    struct OnChange : EventHandler
    {
        template <class T>
        OnChange(T &&action) : action_(std::forward<T>(action)) {}

        bool Check(Handle handle, std::uint32_t message, std::uint64_t wparam, std::int64_t lparam) override;
        void Action() override { action_(); }
        constexpr std::optional<std::int64_t> ReturnValue() override { return 0; }

    private:
        std::function<void()> action_;
    };

protected:
    struct LineEditDescription
    {
        /* Basic */
        const char *text = nullptr;
        std::pair<int, int> pos = { 0, 0 };
        std::pair<int, int> size = { 100, 20 };

        /* Misc */
        std::variant<AlignLeft, AlignCenter, AlignRight> align = AlignLeft{};

        TextCase text_case = TextCase::Mixed;

        bool read_only = false;
        bool numbers_only = false;
        bool password_protection = false;
    };

    struct TextEditDescription
    {
        /* Basic */
        const char *text = nullptr;
        std::pair<int, int> pos = { 0, 0 };
        std::pair<int, int> size = { 200, 200 };

        /* Misc */
        bool h_scroll = false;
        bool v_scroll = false;
        std::variant<AlignLeft, AlignCenter, AlignRight> align = AlignLeft{ false };
        bool auto_v_scroll = false;

        TextCase text_case = TextCase::Mixed;

        bool read_only = false;
        bool numbers_only = false;
        bool password_protection = false;

        bool enter_key_for_carrying = true;
    };

    Edit(Window &window, const std::variant<LineEditDescription, TextEditDescription> &edit_description);

private:
    struct DescriptionResolver;
};

struct LineEdit : Edit
{
    using Description = LineEditDescription;

    explicit LineEdit(Window &window, const Description &description)
        : Edit(window, description) {}
};

struct TextEdit : Edit
{
    using Description = TextEditDescription;

    explicit TextEdit(Window &window, const Description &description)
        : Edit(window, description) {}
};

#endif /* WINDOWLIB_LINE_EDIT_H_ */
