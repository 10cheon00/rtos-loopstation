#ifndef UI_RENDERER_CONFIGS_HPP
#define UI_RENDERER_CONFIGS_HPP

#include <cstdint>

#include "gmg12864_lcd.hpp"
#include "slot_index.hpp"

inline constexpr uint8_t CHARACTER_HEIGHT = 5;
inline constexpr uint8_t PANEL_LABEL_HEIGHT = CHARACTER_HEIGHT + 1;
inline constexpr uint8_t PANEL_LABEL_LINE_Y = PANEL_LABEL_HEIGHT + 1;
inline constexpr uint8_t SLOT_WIDTH =
    SCREEN_WIDTH / static_cast<uint8_t>(SlotIndex::COUNT);
inline constexpr uint8_t PADDING = 2;
inline constexpr uint8_t ICON_HEIGHT = 16;
inline constexpr uint8_t TWO_LINE_HEIGHT = CHARACTER_HEIGHT * 2 + 1;
inline constexpr uint8_t VALUE_BASELINE =
    PANEL_LABEL_LINE_Y + PADDING + TWO_LINE_HEIGHT;
inline constexpr uint8_t LABEL_TOP = SCREEN_HEIGHT - 1 - TWO_LINE_HEIGHT;
inline constexpr uint8_t GRAPHIC_TOP = VALUE_BASELINE + PADDING;
inline constexpr uint8_t GRAPHIC_CENTER_Y =
    GRAPHIC_TOP + (LABEL_TOP - PADDING - GRAPHIC_TOP) / 2;

extern const uint8_t u8g2_font_ref4x5_prop_v4_tr[];

#endif
