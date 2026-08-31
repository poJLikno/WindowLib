#ifndef WINDOWLIB_WND_BASE_H_
#define WINDOWLIB_WND_BASE_H_

#include "Handle.h"

struct WndBase : HandleOwner
{
    /* Methods */
    std::int64_t SendMsg(std::uint32_t message, std::uint64_t wparam, std::int64_t lparam) const;
    void Update();/* Use it for force WM_PAINT immediately. [instead of InvalidateRect, wait until msg queue becomes empty] */

    bool IsVisible() const;
    void Show(bool flag);

    bool GetInputState() const;
    void SetInputState(bool flag);

    int GetUtf16TextLength() const;
    std::string GetText() const;
    void SetText(std::string_view text);

    std::int64_t GetStyle() const;
    void SetStyle(std::int64_t style);

    std::pair<int, int> GetSize() const;
    void SetSize(std::pair<int, int> size);

protected:
    WndBase() = default;
};

#endif /* WINDOWLIB_WND_BASE_H_ */
