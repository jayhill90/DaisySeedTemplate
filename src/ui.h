/**
 * @file ui.h
 * @brief User interface handling for OLED display and encoder
 *
 * Manages the OLED display menu system and rotary encoder input.
 * Customize menu pages and items for your specific project.
 */

#pragma once

#include "daisy_seed.h"
#include "dev/oled_ssd130x.h"

namespace daisytemplate {

/**
 * @brief Menu pages - customize for your project
 */
enum class MenuPage {
    kMain = 0,
    kParam1,      // e.g., Oscillator, Effect Type, Sequence
    kParam2,      // e.g., Filter, Modulation, Tempo
    kSettings,    // e.g., MIDI channel, Calibration
    kCount
};

/**
 * @brief Menu item names - customize for your project
 */
constexpr const char* kMainMenuItems[] = {
    "Parameters",
    "Mode",
    "Settings"
};

constexpr const char* kParam1Items[] = {
    "Option 1",
    "Option 2",
    "Option 3"
};

/**
 * @brief User interface controller
 *
 * Handles OLED display rendering and encoder input processing.
 */
class UserInterface {
public:
    // OLED type: 128x64 SSD1306 via SPI
    using OledDisplay = daisy::OledDisplay<daisy::SSD130x4WireSpi128x64Driver>;

    UserInterface() = default;
    ~UserInterface() = default;

    /**
     * @brief Initialize the UI
     * @param seed Reference to Daisy Seed hardware
     */
    void Init(daisy::DaisySeed& seed);

    /**
     * @brief Process encoder input and update display
     * @param encoder_increment Encoder rotation delta
     * @param encoder_pressed Encoder button state
     */
    void Process(int encoder_increment, bool encoder_pressed);

    /**
     * @brief Get current menu page
     */
    MenuPage GetCurrentPage() const { return current_page_; }

    /**
     * @brief Get selected item index on current page
     */
    int GetSelectedItem() const { return selected_item_; }

private:
    OledDisplay display_;

    MenuPage current_page_ = MenuPage::kMain;
    int selected_item_ = 0;
    int num_items_ = 3;  // Items on current page
    bool editing_ = false;

    // Debouncing
    uint32_t last_press_time_ = 0;
    static constexpr uint32_t kDebounceMs = 200;

    // Display rendering
    void Render();
    void RenderMainPage();
    void RenderParam1Page();
    void RenderParam2Page();
    void RenderSettingsPage();

    // Navigation handlers
    void HandleNavigation(int increment, bool pressed);
    void NavigateToPage(MenuPage page);

    // Drawing helpers
    void DrawHeader(const char* title);
    void DrawMenuItem(int y, const char* text, bool selected);
    void DrawParameter(int y, const char* name, int value, bool selected);
    void DrawParameter(int y, const char* name, float value, bool selected);
};

} // namespace daisytemplate
