#ifndef WINDOWLIB_IMAGEBOX_H_
#define WINDOWLIB_IMAGEBOX_H_

#include <variant>

#include "../../Utils/FastPIMPL.h"

#include "../Widget.h"

#include "../../Graphics/Image/Image.h"

struct Box : Widget
{
protected:
    struct FrameBoxDescription
    {
        std::pair<int, int> pos = { 0, 0 };
        std::pair<int, int> size = { 100, 100 };
    };

    struct ImageBoxDescription
    {
        std::variant<const Image *, Image::Type> image_or_type = nullptr;
        std::pair<int, int> pos = { 0, 0 };
        std::pair<int, int> size = { -1, -1 };/* real size or stretch */
    };

    Box(Window &window,const std::variant<FrameBoxDescription, ImageBoxDescription> &box_description);

private:
    struct DescriptionResolver;

    using WndBase::GetUtf16TextLength;
    using WndBase::GetText;
    using WndBase::SetText;
};

struct FrameBox : Box
{
    using Description = FrameBoxDescription;

    explicit FrameBox(Window &window, Description description) : Box(window, description) {};
};

struct ImageBox : Box
{
    using Description = ImageBoxDescription;

    explicit ImageBox(Window &window, Description description) : Box(window, description) {
        ImageBoxTypeResolver image_box_type_resolver{ this };
        std::visit(image_box_type_resolver, description.image_or_type);
    };

    void SetImage(const Image *image_ptr);

private:
    FastPIMPL<Image::Type> image_box_type_impl_;

    struct ImageBoxTypeResolver
    {
        /* Assert not null */
        ImageBox *self = nullptr;
        ImageBoxTypeResolver(ImageBox *self) : self(self) {}

        void operator()(Image::Type image_type) {
            self->image_box_type_impl_.create(image_type);
        }
        void operator()(const Image *image_ptr/* Assert not null */) {
            (*this)(image_ptr->GetType());
            self->SetImage(image_ptr);
        }
    };
};

#endif /* WINDOWLIB_IMAGEBOX_H_ */
