#ifndef PAGE_SLOT_RENDERER_HPP
#define PAGE_SLOT_RENDERER_HPP

#include <cstdio>
#include <cstring>
#include <variant>

#include "gmg12864_lcd.hpp"
#include "knob_widget.hpp"
#include "measure_symbols.hpp"
#include "toggle_switch_widget.hpp"
#include "ui_renderer.hpp"

namespace UiRenderer {

struct PageSlotRenderer {
  explicit PageSlotRenderer(SlotIndex index)
      : center_x(static_cast<uint8_t>(index) * SLOT_WIDTH + SLOT_WIDTH / 2) {}

  void operator()(const MenuSlotSnapshot& snapshot) const {
    DrawPanelMenuIcon(snapshot.menu_icon_encoding);
    DrawLabel(snapshot.label);
  }

  void operator()(ParameterSlotSnapshot& snapshot) const {
    auto& value = snapshot.parameter.GetValueVariant();
    DrawParameterValue(value);
    DrawParameterWidget(value);
    DrawLabel(snapshot.label);
  }

  void operator()(std::monostate) const {}

 private:
  static constexpr uint8_t SLOT_WIDTH =
      SCREEN_WIDTH / static_cast<uint8_t>(SlotIndex::COUNT);
  static constexpr uint8_t PADDING = 2;
  static constexpr uint8_t ICON_HEIGHT = 16;
  static constexpr uint8_t TWO_LINE_HEIGHT = CHARACTER_HEIGHT * 2 + 1;
  static constexpr uint8_t VALUE_BASELINE =
      PANEL_LABEL_LINE_Y + PADDING + TWO_LINE_HEIGHT;
  static constexpr uint8_t LABEL_TOP = SCREEN_HEIGHT - 1 - TWO_LINE_HEIGHT;
  static constexpr uint8_t GRAPHIC_TOP = VALUE_BASELINE + PADDING;
  static constexpr uint8_t GRAPHIC_CENTER_Y =
      GRAPHIC_TOP + (LABEL_TOP - PADDING - GRAPHIC_TOP) / 2;

  const uint8_t center_x;

  void DrawCenteredText(const char* text, uint8_t baseline) const {
    auto& driver = Gmg12864::Driver::GetInstance();
    driver.setFont(u8g2_font_ref4x5_prop_v4_tr);
    driver.drawStr(center_x - driver.getStrWidth(text) / 2, baseline, text);
  }

  void DrawNumber(int16_t number) const {
    char text[7];  // "-32768"과 종료 문자
    std::snprintf(text, sizeof(text), "%d", static_cast<int>(number));
    DrawCenteredText(text, VALUE_BASELINE);
  }

  void DrawParameterValue(ParameterModel::ValueVariant& value) const {
    using namespace ParameterModel;
    if (auto* toggle = std::get_if<ToggleValue>(&value)) {
      DrawCenteredText(toggle->is_on ? "ON" : "OFF", VALUE_BASELINE);
    } else if (auto* range = std::get_if<UnsignedRangeValue>(&value)) {
      DrawNumber(range->current);
    } else if (auto* fx = std::get_if<FxSelectedFxEnumValue>(&value)) {
      DrawCenteredText(fx->enum_name_table[static_cast<int16_t>(fx->value)],
                       VALUE_BASELINE);
    } else if (auto* rate = std::get_if<RateValue>(&value)) {
      if (rate->IsMeasure()) {
        Symbol::RenderMeasureSymbol(rate->ToMeasure(), center_x, VALUE_BASELINE);
      } else {
        DrawNumber(rate->ToUnsignedRangeValue());
      }
    }
  }

  void DrawParameterWidget(ParameterModel::ValueVariant& value) const {
    using namespace ParameterModel;
    const uint8_t x = center_x - KNOB_WIDGET_WIDTH / 2;
    const uint8_t y = GRAPHIC_CENTER_Y - KNOB_WIDGET_HEIGHT / 2;
    if (auto* toggle = std::get_if<ToggleValue>(&value)) {
      UiWidget::DrawToggleSwitchWidget(
          center_x - TOGGLE_SWITCH_WIDGET_WIDTH / 2,
          GRAPHIC_CENTER_Y - TOGGLE_SWITCH_WIDGET_HEIGHT / 2, *toggle);
    } else if (auto* range = std::get_if<UnsignedRangeValue>(&value)) {
      UiWidget::DrawKnobWidget(x, y, range->min, range->max, range->current);
    } else if (auto* fx = std::get_if<FxSelectedFxEnumValue>(&value)) {
      UiWidget::DrawKnobWidget(x, y, static_cast<int16_t>(fx->min),
                               static_cast<int16_t>(fx->max),
                               static_cast<int16_t>(fx->value));
    } else if (auto* rate = std::get_if<RateValue>(&value)) {
      UiWidget::DrawKnobWidget(x, y, rate->min, rate->max + rate->measure_offset,
                               rate->current);
    }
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
    DrawCenteredText(label, LABEL_TOP + CHARACTER_HEIGHT);
    const char* newline = std::strchr(label, '\n');
    if (newline && newline[1]) {
      DrawCenteredText(newline + 1, LABEL_TOP + TWO_LINE_HEIGHT);
    }
  }
};

}  // namespace UiRenderer

#endif
