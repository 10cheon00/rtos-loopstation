#include "ui_renderer.hpp"

#include <cstdio>

#include "gmg12864_lcd.hpp"
#include "page_slot_renderer.hpp"

namespace UiRenderer {

using namespace Gmg12864;

static void DrawArrowLeft4x5(uint8_t x, uint8_t y);
static void DrawArrowRight4x5(uint8_t x, uint8_t y);

// TODO:
// 패널 이동 화살표 표시도 자동화할 수 있지 않을까?
Status DrawPanelHeader(const char* panel_name, PageNavigationBitset bitset) {
  Driver& driver = Driver::GetInstance();
  driver.setFont(u8g2_font_ref4x5_prop_v4_tr);
  driver.drawStr(1, PANEL_LABEL_HEIGHT, panel_name);
  driver.drawLine(0, PANEL_LABEL_LINE_Y, SCREEN_WIDTH, PANEL_LABEL_LINE_Y);
  if (bitset.HasPageNavigation(PageNavigation::LEFT_ARROW)) {
    DrawArrowLeft4x5(117, PANEL_LABEL_HEIGHT);
  }
  if (bitset.HasPageNavigation(PageNavigation::RIGHT_ARROW)) {
    DrawArrowRight4x5(122, PANEL_LABEL_HEIGHT);
  }
  return Status::OK;
}

void DrawTempo(float bpm) {
  char text[16] = "-- BPM";
  if (bpm > 0) {
    const unsigned tenths = static_cast<unsigned>(bpm * 10 + 0.5f);
    std::snprintf(text, sizeof(text), "%u.%u BPM", tenths / 10, tenths % 10);
  }
  auto& driver = Driver::GetInstance();
  driver.setFont(u8g2_font_ref4x5_prop_v4_tr);
  driver.drawStr(SCREEN_WIDTH - driver.getStrWidth(text) - PADDING,
                 PANEL_LABEL_HEIGHT, text);
}

Status DrawPageSlot(PageSlotSnapshotVariant& variant, SlotIndex slot_index) {
  if (slot_index >= SlotIndex::COUNT) {
    return Status::ERROR;
  }
  std::visit(PageSlotRenderer{slot_index}, variant);
  return Status::OK;
}

static void DrawArrowLeft4x5(uint8_t x, uint8_t y) {
  Driver& driver = Driver::GetInstance();
  driver.drawVLine(x, y - 3, 1);
  driver.drawVLine(x + 1, y - 4, 3);
  driver.drawVLine(x + 2, y - 4, 3);
  driver.drawVLine(x + 3, y - 5, 5);
}

static void DrawArrowRight4x5(uint8_t x, uint8_t y) {
  Driver& driver = Driver::GetInstance();
  driver.drawVLine(x, y - 5, 5);
  driver.drawVLine(x + 1, y - 4, 3);
  driver.drawVLine(x + 2, y - 4, 3);
  driver.drawVLine(x + 3, y - 3, 1);
}

}  // namespace UiRenderer
