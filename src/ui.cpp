/**
 * @file ui.cpp
 * @brief User interface implementation
 */

#include "ui.h"
#include <cstdio>

using namespace daisy;

namespace daisytemplate {

void UserInterface::Init(DaisySeed& seed) {
    // Configure OLED display
    OledDisplay::Config display_config;

    display_config.driver_config.transport_config.pin_config.dc =
        seed.GetPin(9);   // D9
    display_config.driver_config.transport_config.pin_config.reset =
        seed.GetPin(30);  // D30

    display_.Init(display_config);
    display_.Fill(false);
    display_.Update();
}

void UserInterface::Process(int encoder_increment, bool encoder_pressed) {
    // Handle input
    HandleNavigation(encoder_increment, encoder_pressed);

    // Update display
    Render();
}

void UserInterface::HandleNavigation(int increment, bool pressed) {
    // Handle encoder rotation
    if (increment != 0) {
        if (editing_) {
            // Adjust current parameter value
            // TODO: Implement parameter adjustment
        } else {
            // Navigate menu items
            selected_item_ += increment;
            if (selected_item_ < 0) selected_item_ = num_items_ - 1;
            if (selected_item_ >= num_items_) selected_item_ = 0;
        }
    }

    // Handle encoder press with debouncing
    if (pressed) {
        uint32_t now = System::GetNow();
        if (now - last_press_time_ > kDebounceMs) {
            last_press_time_ = now;

            if (current_page_ == MenuPage::kMain) {
                // Navigate to selected submenu
                switch (selected_item_) {
                    case 0: NavigateToPage(MenuPage::kParam1); break;
                    case 1: NavigateToPage(MenuPage::kParam2); break;
                    case 2: NavigateToPage(MenuPage::kSettings); break;
                }
            } else {
                // Toggle editing or go back
                if (editing_) {
                    editing_ = false;
                } else if (selected_item_ == 0) {
                    // First item is "Back"
                    NavigateToPage(MenuPage::kMain);
                } else {
                    editing_ = true;
                }
            }
        }
    }
}

void UserInterface::NavigateToPage(MenuPage page) {
    current_page_ = page;
    selected_item_ = 0;
    editing_ = false;

    // Set number of items per page
    switch (page) {
        case MenuPage::kMain:
            num_items_ = 3;
            break;
        case MenuPage::kParam1:
        case MenuPage::kParam2:
        case MenuPage::kSettings:
            num_items_ = 4;  // Back + 3 items
            break;
        default:
            num_items_ = 1;
    }
}

void UserInterface::Render() {
    display_.Fill(false);

    switch (current_page_) {
        case MenuPage::kMain:
            RenderMainPage();
            break;
        case MenuPage::kParam1:
            RenderParam1Page();
            break;
        case MenuPage::kParam2:
            RenderParam2Page();
            break;
        case MenuPage::kSettings:
            RenderSettingsPage();
            break;
        default:
            break;
    }

    display_.Update();
}

void UserInterface::RenderMainPage() {
    DrawHeader("MAIN MENU");

    DrawMenuItem(16, "Parameters", selected_item_ == 0);
    DrawMenuItem(28, "Mode", selected_item_ == 1);
    DrawMenuItem(40, "Settings", selected_item_ == 2);
}

void UserInterface::RenderParam1Page() {
    DrawHeader("PARAMETERS");

    DrawMenuItem(16, "< Back", selected_item_ == 0);
    DrawParameter(28, "Param 1", 50, selected_item_ == 1);
    DrawParameter(40, "Param 2", 75, selected_item_ == 2);
    DrawParameter(52, "Param 3", 25, selected_item_ == 3);
}

void UserInterface::RenderParam2Page() {
    DrawHeader("MODE");

    DrawMenuItem(16, "< Back", selected_item_ == 0);
    DrawMenuItem(28, "Option A", selected_item_ == 1);
    DrawMenuItem(40, "Option B", selected_item_ == 2);
    DrawMenuItem(52, "Option C", selected_item_ == 3);
}

void UserInterface::RenderSettingsPage() {
    DrawHeader("SETTINGS");

    DrawMenuItem(16, "< Back", selected_item_ == 0);
    DrawParameter(28, "MIDI Ch", 1, selected_item_ == 1);
    DrawMenuItem(40, "Calibrate", selected_item_ == 2);
    DrawMenuItem(52, "About", selected_item_ == 3);
}

void UserInterface::DrawHeader(const char* title) {
    display_.SetCursor(0, 0);
    display_.WriteString(title, Font_7x10, true);

    // Draw separator line
    for (int x = 0; x < 128; x++) {
        display_.DrawPixel(x, 12, true);
    }
}

void UserInterface::DrawMenuItem(int y, const char* text, bool selected) {
    if (selected) {
        // Draw selection indicator
        display_.SetCursor(0, y);
        display_.WriteString(">", Font_6x8, true);
    }
    display_.SetCursor(10, y);
    display_.WriteString(text, Font_6x8, true);
}

void UserInterface::DrawParameter(int y, const char* name, int value, bool selected) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%s: %d", name, value);
    DrawMenuItem(y, buf, selected);
}

void UserInterface::DrawParameter(int y, const char* name, float value, bool selected) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%s: %.1f", name, value);
    DrawMenuItem(y, buf, selected);
}

} // namespace daisytemplate
