#ifndef UI_RENDERER_UTILS_HPP
#define UI_RENDERER_UTILS_HPP

#include <cstdint>

#include "gmg12864_lcd.hpp"
#include "ui_renderer_configs.hpp"

namespace UiRenderer {

inline void DrawCenteredText(const char* text, const uint8_t baseline,
                             const uint8_t center_x) {
  auto& driver = Gmg12864::Driver::GetInstance();
  driver.setFont(u8g2_font_ref4x5_prop_v4_tr);
  driver.drawStr(center_x - driver.getStrWidth(text) / 2, baseline, text);
}

}  // namespace UiRenderer

#endif
