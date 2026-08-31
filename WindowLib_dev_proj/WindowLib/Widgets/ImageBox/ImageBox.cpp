#include "ImageBox.h"

#include <exception>
#include <windows.h>

#include "../../Logger/Logger.h"

#include "../../DPIAwareness/DPIAwareness.h"

struct Box::DescriptionResolver
{
    /* Basic */
    std::pair<int, int> pos = { 0, 0 };
    std::pair<int, int> size = { 0, 0 };

    std::uint32_t style = WS_VISIBLE | WS_CHILD;

    /* Basics */
    void set_desc(const auto &box_description) {
        pos = box_description.pos;
        size = box_description.size;
    }

    /* Image or its type */
    void operator()(const Image *image_ptr) {
        if (!image_ptr) {
            Logger::log_error("Couldn't set image type: its ptr is null!");
            std::terminate();
        }

        if (auto [w, h] = size; w == h && h == -1) size = image_ptr->GetSize();
        (*this)(image_ptr->GetType());
    }
    void operator()(Image::Type image_type) {
        if (auto [w, h] = size; w == h && h == -1) size = {100, 100};

        style |= SS_REALSIZECONTROL;

        switch (image_type)
        {
        case Image::Type::Bitmap: style |= SS_BITMAP; break;
        case Image::Type::Cursor: [[fallthrough]] ;
        case Image::Type::Icon: style |= SS_ICON; break;
        default: Logger::log_error("Couldn't set image type!"); std::terminate();
        }
    }

    /* Descriptions */
    void operator()(const FrameBoxDescription &box_description) {
        style |= SS_BLACKFRAME;
        set_desc(box_description);
    }
    void operator()(const ImageBoxDescription &box_description) {
        set_desc(box_description);
        std::visit(*this, box_description.image_or_type);
    }
};

Box::Box(Window &window, const std::variant<FrameBoxDescription, ImageBoxDescription> &box_description)
{
    DescriptionResolver description_resolver;
    std::visit(description_resolver, box_description);

    /* Init widget */
    if (!InitWidget(L"static", nullptr, description_resolver.style, description_resolver.pos, description_resolver.size, window)) {
        Logger::log_error_with_code("Couldn't create frame!");
    }
}

void ImageBox::SetImage(const Image *image_ptr)
{
    /* Assert */
    if (!image_ptr || !(*image_ptr) || image_ptr->GetType() != *image_box_type_impl_) {
        Logger::log_error("Couldn't set image!");
        return;
    }

    std::uint32_t type = 0;
    switch (*image_box_type_impl_)
    {
    case Image::Type::Bitmap: type = IMAGE_BITMAP; break;
    case Image::Type::Icon: type = IMAGE_ICON; break;
    case Image::Type::Cursor: type = IMAGE_CURSOR; break;
    default: Logger::log_error("Couldn't define image type!"); std::terminate();
    }

    SendMsg(STM_SETIMAGE, type, image_ptr->GetHandle());
}
