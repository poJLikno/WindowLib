#include "Image.h"

#include <exception>
#include <windows.h>

#include "../../Utils/TextUtils/TextUtils.h"

#include "../../Logger/Logger.h"

#include "../../ThisComponent/ThisComponent.h"

void Image::LoadHandle(std::variant<FromFile, FromResource, FromGlobalResource> source)
{
    struct ImageResourceResolver
    {
        HINSTANCE instance = nullptr;
        wchar_t *source_value = nullptr;
        std::uint32_t type = 0;
        std::uint32_t load_method = 0;
        bool is_global = false;

        /* Help */
        std::unique_ptr<wchar_t[]> tmp_path_holder = nullptr;

        void SetImageType(Image::Type image_type) {
            switch (image_type)
            {
            case Image::Type::Bitmap: type = IMAGE_BITMAP; break;
            case Image::Type::Icon: type = IMAGE_ICON; break;
            case Image::Type::Cursor: type = IMAGE_CURSOR; break;
            default: Logger::log_error("Couldn't set image type!"); std::terminate();
            }
        }

        void operator()(FromFile source) {
            tmp_path_holder = utf8_to_utf16(source.path);
            source_value = tmp_path_holder.get();
            load_method = LR_LOADFROMFILE;
        }
        void operator()(FromResource source) {
            instance = ThisComponent::GetInstance();
            source_value = MAKEINTRESOURCE(source.id);
        }
        void operator()(FromGlobalResource source) {
            source_value = source.global_id;
            load_method = LR_SHARED;
            is_global = true;
        }
    };

    ImageResourceResolver image_resource_resolver;
    image_resource_resolver.SetImageType(image_type_);
    std::visit(image_resource_resolver, source);

    handle_ = Handle(LoadImageW(image_resource_resolver.instance, image_resource_resolver.source_value,
        image_resource_resolver.type, 0, 0,
        image_resource_resolver.load_method));
    if (!handle_) {
        Logger::log_error_with_code("Couldn't load image!");
    }
    /* Set resource status */
    is_global_ = image_resource_resolver.is_global;
}

std::pair<int, int> Image::GetSize() const
{
    if (!handle_) {
        Logger::log_error("Couldn't get image size: no image handle!");
        return { -1, -1 };
    }

    if (auto [w, h] = size_; w == h && h == -1) {
        BITMAP bitmap_info{};
        ICONINFO icon_info{};

        switch (image_type_)
        {
        case Type::Bitmap: GetObjectW(handle_, sizeof(bitmap_info), &bitmap_info); break;
        case Type::Cursor: [[fallthrough]];
        case Type::Icon:
            GetIconInfo(handle_, &icon_info);
            GetObjectW(icon_info.hbmColor, sizeof(bitmap_info), &bitmap_info);
            break;
        default: Logger::log_error("Couldn't define image type!"); std::terminate();
        }

        size_ = { bitmap_info.bmWidth, bitmap_info.bmHeight };
    }

    return size_;
}

Image::~Image() noexcept
{
    if (handle_ && !is_global_) {
        switch (image_type_)
        {
        case Image::Type::Bitmap: DeleteObject(handle_); break;
        case Image::Type::Icon: DestroyIcon(handle_); break;
        case Image::Type::Cursor: DestroyCursor(handle_); break;
        default: Logger::log_error("Couldn't define image type!"); std::terminate();
        }
    }
}
