#ifndef WINDOWLIB_COMBO_BOX_H_
#define WINDOWLIB_COMBO_BOX_H_

#include "../Widget.h"

struct ComboBox : Widget
{
    struct Description
    {
        std::vector<const char *> items;
        std::pair<int, int> pos = { 0, 0 };
        std::pair<int, int> size = { 100, 100 };
        bool allow_custom_text = false;
    };

    explicit ComboBox(Window &window, const Description &description);

    struct Item
    {
        int id = -1;
        std::string text;
    };

    auto GetItemsCount() const { return items_count_; }

    void AppendItem(const char *text);
    void RemoveItem(int id);
    void RemoveAllItems();

    ComboBox::Item GetItem(int id) const;
    ComboBox::Item GetCurrentItem() const;

    void SelectItem(int id) const;
    void ClearSelection() const;

    /* Event handlers */
    struct OnChangeItem : EventHandler
    {
        template <class T>
        OnChangeItem(T &&action) : action_(std::forward<T>(action)) {}

        bool Check(Handle handle, std::uint32_t message, std::uint64_t wparam, std::int64_t lparam) override;
        void Action() override { action_(); }
        constexpr std::optional<std::int64_t> ReturnValue() override { return 0; }

    private:
        std::function<void()> action_;
    };

    struct OnTextEdit : EventHandler
    {
        template <class T>
        OnTextEdit(T &&action) : action_(std::forward<T>(action)) {}

        bool Check(Handle handle, std::uint32_t message, std::uint64_t wparam, std::int64_t lparam) override;
        void Action() override { action_(); }
        constexpr std::optional<std::int64_t> ReturnValue() override { return 0; }

    private:
        std::function<void()> action_;
    };

private:
    int items_count_ = 0;
    bool select_default_ = true;
};

#endif /* WINDOWLIB_COMBO_BOX_H_ */
