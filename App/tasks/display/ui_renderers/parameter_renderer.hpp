#ifndef PARAMETER_RENDERER_HPP
#define PARAMETER_RENDERER_HPP

#include <cstdio>
#include <cstdint>
#include <variant>

#include "knob_widget.hpp"
#include "measure_symbols.hpp"
#include "parameter_value.hpp"
#include "toggle_switch_widget.hpp"
#include "ui_renderer_configs.hpp"
#include "ui_renderer_utils.hpp"

namespace UiRenderer {

inline void DrawNumber(const int16_t number, const uint8_t center_x) {
  char text[7];  // "-32768"과 종료 문자
  std::snprintf(text, sizeof(text), "%d", static_cast<int>(number));
  DrawCenteredText(text, VALUE_BASELINE, center_x);
}

struct ParameterRenderer {
  const uint8_t center_x;
  const uint8_t x = center_x - KNOB_WIDGET_WIDTH / 2;
  const uint8_t y = GRAPHIC_CENTER_Y - KNOB_WIDGET_HEIGHT / 2;

  void operator()(ParameterModel::ToggleValue& toggle) {
    DrawCenteredText(toggle.is_on ? "ON" : "OFF", VALUE_BASELINE, center_x);
    UiWidget::DrawToggleSwitchWidget(
        center_x - TOGGLE_SWITCH_WIDGET_WIDTH / 2,
        GRAPHIC_CENTER_Y - TOGGLE_SWITCH_WIDGET_HEIGHT / 2, toggle);
  }

  void operator()(ParameterModel::UnsignedRangeValue& unsigned_range) {
    DrawNumber(unsigned_range.current, center_x);
    UiWidget::DrawKnobWidget(x, y, unsigned_range.min, unsigned_range.max,
                             unsigned_range.current);
  }

  void operator()(ParameterModel::FxSelectedFxEnumValue& fx) {
    DrawCenteredText(fx.enum_name_table[static_cast<int16_t>(fx.value)],
                     VALUE_BASELINE, center_x);
    UiWidget::DrawKnobWidget(x, y, static_cast<int16_t>(fx.min),
                             static_cast<int16_t>(fx.max),
                             static_cast<int16_t>(fx.value));
  }

  void operator()(ParameterModel::RateValue& rate) {
    if (rate.IsMeasure()) {
      Symbol::RenderMeasureSymbol(rate.ToMeasure(), center_x, VALUE_BASELINE);
    } else {
      DrawNumber(rate.ToUnsignedRangeValue(), center_x);
    }
    UiWidget::DrawKnobWidget(x, y, rate.min, rate.max + rate.measure_offset,
                             rate.current);
  }

  void operator()(std::monostate& monostate) {
    // NOP;
  }
};

}  // namespace UiRenderer

#endif
