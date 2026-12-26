#ifndef PAGE_SLOT_RENDERER_HPP
#define PAGE_SLOT_RENDERER_HPP

#include <cstring>
#include <variant>

#include "gmg12864_lcd.hpp"
#include "parameter_renderer.hpp"
#include "ui_renderer.hpp"
#include "ui_renderer_utils.hpp"

namespace UiRenderer {

struct PageSlotRenderer {
  explicit PageSlotRenderer(SlotIndex index)
      : center_x(static_cast<uint8_t>(index) * SLOT_WIDTH + SLOT_WIDTH / 2) {}

  void operator()(const MenuSlotSnapshot& snapshot) const {
    DrawPanelMenuIcon(snapshot.menu_icon_encoding);
    DrawLabel(snapshot.label);
  }

  void operator()(ParameterSlotSnapshot& snapshot) const {
    auto& value_variant = snapshot.parameter.GetValueVariant();
    DrawParameter(value_variant);
    DrawLabel(snapshot.label);
  }

  void operator()(std::monostate) const {}

 private:
  const uint8_t center_x;

  void DrawParameter(ParameterModel::ValueVariant& value_variant) const {
    std::visit(ParameterRenderer{center_x}, value_variant);
  }

  void DrawPanelMenuIcon(MenuIconEncoding icon) const {
    auto& driver = Gmg12864::Driver::GetInstance();
    const auto encoding = static_cast<uint16_t>(icon);
    driver.setFont(u8g2_font_open_iconic_all_2x_t);
    driver.drawGlyph(center_x - driver.GetGlyphWidth(encoding) / 2,
                     GRAPHIC_CENTER_Y + ICON_HEIGHT / 2, encoding);
  }

  void DrawLabel(const char* label) const {
    // u8g2는 줄바꿈 문자에서 첫 줄의 폭 계산과 출력을 멈춘다.
    DrawCenteredText(label, LABEL_TOP + CHARACTER_HEIGHT, center_x);
    const char* newline = std::strchr(label, '\n');
    if (newline && newline[1]) {
      DrawCenteredText(newline + 1, LABEL_TOP + TWO_LINE_HEIGHT, center_x);
    }
  }
};

}  // namespace UiRenderer

#endif
