#ifndef WINDOWLIB_IMAGE_H_
#define WINDOWLIB_IMAGE_H_

#include <utility>
#include <variant>
#include "../../Basics/Handle.h"

struct Image : HandleOwner
{
    /* Image type */
    enum class Type : std::uint8_t { Bitmap, Icon, Cursor };
    Type GetType() const { return image_type_; }

    /* Load method */
    struct FromFile { const char *path = nullptr; };
    struct FromResource { int id = -1; };
    struct FromGlobalResource { wchar_t *global_id = nullptr; };

    std::pair<int, int> GetSize() const;

    ~Image() noexcept;

protected:
    bool is_global_ = false;

    Image(Type image_type) : image_type_(image_type) {}

    void LoadHandle(std::variant<FromFile, FromResource, FromGlobalResource> source);

private:
    Type image_type_;
    mutable std::pair<int, int> size_ = { -1, -1 };

    friend void swap(Image &first, Image &second) noexcept {
        using std::swap;
        swap(first.handle_, second.handle_);
        swap(first.size_, second.size_);
        swap(first.image_type_, second.image_type_);
        swap(first.is_global_, second.is_global_);
    }
};

struct Bitmap : Image
{
    Bitmap() : Image(Type::Bitmap) {};

    /* Move only */
    Bitmap(Bitmap &&obj) noexcept : Image(Type::Bitmap) {
        *this = std::move(obj);
    }
    Bitmap &operator=(Bitmap &&obj) & noexcept {
        if (this != &obj) {
            swap(*this, obj);
        }

        return *this;
    }
    /**/

    static Bitmap Load(std::variant<FromFile, FromResource, FromGlobalResource> source) {
        Bitmap bitmap;
        bitmap.LoadHandle(source);

        return bitmap;
    }
};

struct Icon : Image
{
    Icon() : Image(Type::Icon) {};

    /* Move only */
    Icon(Icon &&obj) noexcept : Image(Type::Icon) {
        *this = std::move(obj);
    }
    Icon &operator=(Icon &&obj) & noexcept {
        if (this != &obj) {
            swap(*this, obj);
        }

        return *this;
    }
    /**/

    static Icon Load(std::variant<FromFile, FromResource, FromGlobalResource> source) {
        Icon icon;
        icon.LoadHandle(source);

        return icon;
    }
};

struct Cursor : Image
{
    Cursor() : Image(Type::Cursor) {};

    /* Move only */
    Cursor(Cursor &&obj) noexcept : Image(Type::Cursor) {
        *this = std::move(obj);
    }
    Cursor &operator=(Cursor &&obj) & noexcept {
        if (this != &obj) {
            swap(*this, obj);
        }

        return *this;
    }
    /**/

    static Cursor Load(std::variant<FromFile, FromResource, FromGlobalResource> source) {
        Cursor cursor;
        cursor.LoadHandle(source);

        return cursor;
    }
};

#endif /* WINDOWLIB_IMAGE_H_ */
