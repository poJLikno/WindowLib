#include <iostream>

#define WINDOWLIB_APPLY_SETTINGS
//#define WINDOWLIB_USE_CUSTOM_ENTRY_POINT
//#define WINDOWLIB_HIDE_CONSOLE
#define WINDOWLIB_USE_MANIFEST
#include "WindowLib/WindowLib.h"

#include <windows.h>

#include "resource.h"

int main(int argc, const char **argv)
{
    console_utf8_setup();
    
    auto exec = []() {
        Logger::EnableConsoleLog();
        DPIAwareness::AwareProcess();
        Application app;

        std::vector<std::unique_ptr<Window>> wnd_list;

        bool should_move = true;
        FastPIMPL<Label> label_on_mouse_impl;

        Icon test_icon_1 = Icon::Load(Image::FromResource{ .id = IDI_ICON1 });
        Window main_window({ .text = "Рус окно + Eng!", .icon_ptr = &test_icon_1, .widget_background_color = HOLLOW_BRUSH/*1*/,
            .custom_message_dispatcher = [&label_on_mouse_impl, &should_move](auto &wnd, auto msg, auto wp, auto lp)->std::optional<std::int64_t> {
                if (msg == 0x0201/*WM_LBUTTONDOWN*/) {
                    std::cout << "Left button was pressed!\n";
                    should_move = !should_move;
                    return 0;
                }
                if (msg == 0x0005/*WM_SIZE*/) {
                    std::cout << "Ресайз виджетов не мешает кастомной обработке событий!\n";
                    return 0;
                }
                if (msg == 0x0200/*WM_MOUSEMOVE*/) {
                    if (label_on_mouse_impl && should_move) {
                        auto [w, h] = label_on_mouse_impl->GetSize();
                        label_on_mouse_impl->SetPos(/*Mouse pos*/{ DPIAwareness::Downscale(lp & 0xffff/*x*/), DPIAwareness::Downscale((lp >> 16) & 0xffff/*y*/) });
                        auto [x, y] = label_on_mouse_impl->GetPos();
                        //std::cout << "Label & mouse pos: " << x << " x " << y << "\n";
                    }
                    return 0;
                }

                return std::nullopt;
            } });
        if (!main_window) return 0;
        auto def_main_window_size = main_window.GetSize();

        label_on_mouse_impl.create(main_window, Label::Description{ .text = "тексты" });

        /* Menu */
        FastPIMPL<MenuBar> main_menu_impl(main_window);/* Create menu bar */
        if (!*main_menu_impl) return 0;
        MenuBar &main_menu = *main_menu_impl.get();

        FastPIMPL<MenuPoint> pt_1(main_menu, "Пункт 1");
        if (!*pt_1) return 0;
        pt_1->AddEventHandler<MenuPoint::OnClick>([]() { std::cout << ">> Пункт 1\n"; });

        FastPIMPL<SubMenu> pop_menu(main_menu, "Далее (next)");
        if (!*pop_menu) return 0;

        FastPIMPL<MenuPoint> pt_next_hidden;

        MenuPoint pt_next_1(*pop_menu, "inside Пункт 1");
        if (!pt_next_1) return 0;

        pop_menu->AddSeparator();

        MenuPoint pt_next_2(*pop_menu, "inside Пункт 2", MenuPoint::Type::Checked);
        if (!pt_next_2) return 0;
        pt_next_2.AddEventHandler<MenuPoint::OnClick>([&pt_1, &main_menu, &pt_next_2, &main_window]() {
            std::cout << ">> inside Пункт 2\n";
            if (!pt_1)
            {
                pt_1.create(main_menu, "Пункт 1");
                if (!*pt_1) {
                    pt_1.destroy();
                    return;
                }
                pt_1->AddEventHandler<MenuPoint::OnClick>([]() { std::cout << ">> Пункт 1\n"; });
                //main_menu.AttachTo(main_window); /* Reattach */
                main_menu.Update();

                pt_next_2.SetState(true);
            }
            else
            {
                pt_1.destroy();
                //main_menu.AttachTo(main_window); /* Reattach */
                main_menu.Update();
                pt_next_2.SetState(false);
            }
            });

        MenuPoint pt_2(main_menu, "Пункт 2"/* Doesn't work in main menu! -> MenuPoint::Type::Checked*/);
        if (!pt_2) return 0;
        pt_2.AddEventHandler<MenuPoint::OnClick>([&pop_menu, &main_menu, &pt_next_hidden, &main_window]() {
            std::cout << ">> Пункт 2\n";
            if (!pop_menu)
            {
                pop_menu.create(main_menu, "Далее (next)");
                if (!*pop_menu) {
                    pop_menu.destroy();
                    return;
                }

                pt_next_hidden.create(*pop_menu, "Скрытый пункт");
                if (!*pt_next_hidden)
                {
                    pt_next_hidden.destroy();
                    pop_menu.destroy();/* May scope guard */
                    return;
                }

                main_menu.Update();
            }
            else
            {
                pt_next_hidden.destroy();
                pop_menu.destroy();

                main_menu.Update();
            }
            });

        main_menu.Update();
        /* End menu */

        Label lb(main_window, { .text = "Длинный текст для примера", .size = {135, 45}, .align = Label::AlignLeft{.text_truncate = Label::TextTruncate::SingleLineDotsInEnd} });
        if (!lb) return 0;

        LineEdit ln_edit(main_window, { .text = "basic 44текст", .pos = {140, 20} });
        if (!ln_edit) return 0;
        ln_edit.AddEventHandler<Edit::OnChange>([&ln_edit]() {
            std::cout << "New Text: " << ln_edit.GetText() << "\n";
            });

        TextEdit txt_edit(main_window, { .text = "Начните писать...", .pos = {10, 170} });
        if (!txt_edit) return 0;

        Button spawn_btn(main_window, { .text = "Создать окно", .pos = { 50, 50 }, .size = {110, 100} });
        if (!spawn_btn) return 0;
        auto def_spawn_btn_size = spawn_btn.GetSize();
        spawn_btn.AddEventHandler<Button::OnClick>([&wnd_list]() { wnd_list.push_back(std::make_unique<Window>(Window::Description{ .text = "Заспауненное окно!", .custom_message_dispatcher = [](auto &wnd, auto msg, auto wp, auto lp)->std::optional<std::int64_t> {
                if (msg == 0x0003/*WM_MOVE*/) {
                    auto [x, y] = wnd.GetPos();
                    std::cout << "Move: " << x << " x " << y << "\n";
                    auto [x_2, y_2] = wnd.GetClientAreaPos();
                    std::cout << "Move client area: " << x_2 << " x " << y_2 << "\n";
                    std::cout << "WpLp Move (of client area pos): " << DPIAwareness::Downscale(lp & 0xffff/*x*/) << " x " << DPIAwareness::Downscale((lp >> 16) & 0xffff/*y*/) << "\n";
                    std::cout << " -- * --\n";

                    return 0;
                }
                if (msg == 0x0200/*WM_MOUSEMOVE*/) {
                    std::cout << "Mouse pos: " << DPIAwareness::Downscale(lp & 0xffff/*x*/) << " x " << DPIAwareness::Downscale((lp >> 16) & 0xffff/*y*/) << "\n";
                    return 0;
                }
                if (msg == 0x0005/*WM_SIZE*/)
                {
                    auto [w, h] = wnd.GetSize();
                    std::cout << "Resize: " << w << " x " << h << "\n";
                    auto [w_2, h_2] = wnd.GetClientAreaSize();
                    std::cout << "Resize client area: " << w_2 << " x " << h_2 << "\n";
                    std::cout << "WpLp Resize (of client area pos): " << DPIAwareness::Downscale(lp & 0xffff/*x*/) << " x " << DPIAwareness::Downscale((lp >> 16) & 0xffff/*y*/) << "\n";
                    std::cout << " -- * --\n";

                    return 0;
                }
                if (msg == WM_KEYDOWN && wp == 'L')
                {
                    wnd.Destroy();
                    return 0;
                }

                return std::nullopt; }
            }));

        MsgBox::Show({ .message = "Окно заспаунено!\nPress L for exit.", .wnd_text = "Сообщение!", .parent_wnd = wnd_list.rbegin()->get() });
            });
        spawn_btn.AddEventHandler<GenericEvent::OnParentResize>([&main_window, &spawn_btn, def_main_window_size, def_spawn_btn_size]() { spawn_btn.SetSize({ main_window.GetSize().first * def_spawn_btn_size.first / def_main_window_size.first, 100 }); });

        Button on_off_menu_bar(main_window, { .text = "On / Off Меню", .pos = { 500, 50 }, .size = {110, 100} });
        on_off_menu_bar.AddEventHandler<Button::OnClick>([&main_menu_impl, &main_window, &pt_1, &ln_edit]() {
            ln_edit.SelectAllText();

            if (!main_menu_impl)
            {
                main_menu_impl.create(main_window);
                if (!*main_menu_impl)
                {
                    main_menu_impl.destroy();
                    return;
                }

                pt_1.create(*main_menu_impl, "Пункт 1");
                if (!*pt_1) {
                    pt_1.destroy();
                    main_menu_impl.destroy();
                    return;
                }
                pt_1->AddEventHandler<MenuPoint::OnClick>([]() { std::cout << ">> (restored) Пункт 1\n"; });

                main_menu_impl->Update();
            }
            else
            {
                pt_1.destroy();/* unneccesary in this context */
                main_menu_impl.destroy();
            }

            std::cout << main_window.GetText() << " Header size: " << main_window.GetHeaderSize() << "\n";
            std::cout << main_window.GetText() << " Two size border size: " << main_window.GetTwoSideBorderSize() << "\n";
            std::cout << main_window.GetText() << " Bottom size: " << main_window.GetBottomBorderSize() << "\n";

            });
        on_off_menu_bar.AddEventHandler<GenericEvent::OnParentResize>([&btn = on_off_menu_bar, &main_window]() { btn.SetPos({ main_window.GetSize().first / 3, 100/*btn.GetPos().second*/ }); });

        Icon test_icon_2 = Icon::Load(Image::FromResource{ .id = IDI_ICON2 });
        Window second_window({ .text = "2-ое Окно!", .icon_ptr = &test_icon_2, .widget_background_color = 1 });
        if (!second_window) return 0;

        Bitmap bmp = Bitmap::Load(Image::FromFile{ "test-bitmap.bmp" });
        //Icon icon = Icon::Load(Image::FromGlobalResource{ IDI_APPLICATION });
        //Cursor cursor;// = Cursor::Load(Image::FromGlobalResource{ IDC_ARROW });
        ImageBox img_box(second_window, { .image_or_type = &bmp/*&icon*//*&cursor*//*cursor.GetType()*/, .pos = {0, 300}, .size = {100, 100}});

        FastPIMPL<Button> btn_2;

        Button btn(second_window, { "Алоха!", {100, 100}, {200, 150} });
        if (!btn) return 0;
        btn.AddEventHandler<Button::OnClick>([&btn, &btn_2, &main_window]() {
            std::cout << "Button!\n";
            if (!btn_2)
            {
                btn_2.create<Window &, Button::Description>(main_window, { "Кнопа", { 300, 300 }, { 70, 50 } });
                if (!*btn_2) {
                    btn_2.destroy();
                    return;
                }
                btn_2->AddEventHandler<Button::OnClick>([&btn]() { std::cout << "Button #2!\n"; btn.SetInputState(!btn.GetInputState()); });
            }
            else
            {
                btn_2.destroy();
            }
            });
        btn.AddEventHandler<GenericEvent::OnParentResize>([&btn, &second_window]() { btn.SetPos({ second_window.GetSize().first / 3, 100/*btn.GetPos().second*/ }); });

        /* CB */
        CheckBox chk_box_1(second_window, { .text = "Чек-бокс 1", .pos = {10, 50}, .size = {100, 20} });
        chk_box_1.AddEventHandler<Button::OnClick>([&cb = chk_box_1]() {
            std::cout << " * " << cb.GetText() << ": CheckBox OnClick event:\n";
            std::cout << " | " << "(" << std::boolalpha << cb.IsChecked() << ") -> [checked by hands] -> ";
            cb.SetChecked(!cb.IsChecked());
            std::cout << "(" << std::boolalpha << cb.IsChecked() << ")\n";
            });

        CheckBox chk_box_2(second_window, { .text = "Чек-бокс 2", .pos = {10, 80}, .size = {100, 20}, .set_checked = true });
        chk_box_2.AddEventHandler<Button::OnClick>([&cb = chk_box_2]() {
            std::cout << " * " << cb.GetText() << ": CheckBox OnClick event:\n";
            std::cout << " | " << "(" << std::boolalpha << cb.IsChecked() << ") -> [checked by hands] -> ";
            cb.SetChecked(!cb.IsChecked());
            std::cout << "(" << std::boolalpha << cb.IsChecked() << ")\n";
            });

        /* RB */
        struct chkd_btn_callback
        {
            chkd_btn_callback(CheckedButton &rb) : rb_ptr_(&rb) {}

            void operator()() {
                if (!rb_ptr_) return;
                auto &rb = *rb_ptr_;

                if (rb.IsChecked()) {
                    if (prev_event_is_first_of_kb) {
                        std::cout << " | " << rb.GetText() << " (" << std::boolalpha << rb.IsChecked() << "): 2-nd OnClick event\n";
                        prev_event_is_first_of_kb = false;
                    }
                    else {
                        std::cout << rb.GetText() << " (" << std::boolalpha << rb.IsChecked() << "): Mouse click invokes only 1 OnClick event\n";
                    }
                }
                else {
                    std::cout << " * Keyboard arrows invokes 2 OnClick events:\n";
                    std::cout << " | " << rb.GetText() << " (" << std::boolalpha << rb.IsChecked() << "): 1-st OnClick event\n";
                    prev_event_is_first_of_kb = true;
                }
            }

        private:
            CheckedButton *rb_ptr_ = nullptr;
            bool prev_event_is_first_of_kb = false;
        };

        RadioButton rb_1(second_window, { .new_group = true, .text = "Радио-батн 1", .pos = {10, 120}, .size = {150, 20} });
        rb_1.AddEventHandler<Button::OnClick>(chkd_btn_callback(rb_1));

        RadioButton rb_2(second_window, { .text = "Радио-батн 2", .pos = {10, 150}, .size = {150, 20} });
        rb_2.AddEventHandler<Button::OnClick>(chkd_btn_callback(rb_2));


        RadioButton rb_3(second_window, { .new_group = true, .text = "Радио-батн 3", .pos = {10, 200}, .size = {150, 20} });
        rb_3.AddEventHandler<Button::OnClick>(chkd_btn_callback(rb_3));

        RadioButton rb_4(second_window, { .text = "Радио-батн 4", .pos = {10, 230}, .size = {150, 20} });
        rb_4.AddEventHandler<Button::OnClick>([&rb_3, &rb_4]() {
            std::cout << rb_4.GetText() << " (" << std::boolalpha << rb_4.IsChecked() << ") : Don't wanna be checked\n";

            if (rb_4.IsChecked()) {
                rb_4.SetChecked(false);
                rb_3.SetChecked(true);
            }
            });

        /**/
        Icon test_icon_3 = Icon::Load(Image::FromResource{ .id = IDI_ICON3 });
        auto wnd = FastPIMPL<Window>(Window::Description{ .text = "3-е window!", .icon_ptr = &test_icon_3 });
        if (!*wnd) { return 0; }

        ComboBox c_box(*wnd, { .items = {"1-ый", "2-ой", "", "И т. д."}, .pos = {10, 200}, .size = {100, 500}, .allow_custom_text = true });
        c_box.AddEventHandler<ComboBox::OnChangeItem>([&c_box]() {
            auto [id, text] = c_box.GetCurrentItem();
            std::cout << "Измы: [" << id << "] - \"" << text << "\"\n";
            });
        c_box.AddEventHandler<ComboBox::OnTextEdit>([&c_box]() {
            auto text = c_box.GetText();
            std::cout << "Измы текста: \"" << text << "\"\n";
            });

        Button del_btn(*wnd, { .text = "Del", .pos = { 120, 200 } });
        del_btn.AddEventHandler<Button::OnClick>([&c_box]() {
            auto [id, text] = c_box.GetCurrentItem();
            std::cout << "Del [all]: cur_sel - [" << id << "] -- \"" << text << "\" | Do: " << c_box.GetItemsCount() << " -> Posle: ";
            //c_box.RemoveAllItems();
            if (id >= 0) c_box.RemoveItem(id);
            //c_box.AppendItem("Aboba");
            std::cout << c_box.GetItemsCount() << "\n";
            });

        Button btn_3(*wnd, { "Ya кнопка", {50, 60}, {100, 75} });
        if (!btn_3) return 0;
        btn_3.AddEventHandler<Button::OnClick>([&wnd]() { wnd->Destroy(); });

        Window ch_wn({ .text = "CHild window", .size = {200, 200} });
        {/* Make ^ch_wn^ child of ^wnd^ window */
            SetParent(ch_wn.GetHandle(), wnd->GetHandle());
            wnd->Storage<Window>::Append(&ch_wn);
            ch_wn.SetParentWindowPtr(wnd.get());
        }

        std::cout << ch_wn.GetText() << " Header size: " << ch_wn.GetHeaderSize() << "\n";
        std::cout << ch_wn.GetText() << " Two size border size: " << ch_wn.GetTwoSideBorderSize() << "\n";
        std::cout << ch_wn.GetText() << " Bottom size: " << ch_wn.GetBottomBorderSize() << "\n";

        FrameBox frm(ch_wn, { .pos = {110, 110} });

        Button b(ch_wn, { "Biba" });

        std::cout << "Run App...\n";

        {/* Message handler */
            auto key_pressed = [](int key)->bool {
                return GetAsyncKeyState(key) & 0x1001;
            };

            const int exit_key = VK_ESCAPE;

            (void)key_pressed(exit_key);
            while (!key_pressed(exit_key) && app.HandleSingleMessage());

            return 0;
        }/* Or use */
        //return app.Run();
    };

    auto result = exec();
    std::cout << "Final pause...\n";
    std::system("pause");

    return result;
}
