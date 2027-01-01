#include "panel_renderer.hpp"

#include <variant>

#include "gmg12864_lcd.hpp"
#include "menu_icon_encoding.hpp"
#include "page_navigation_bitset.hpp"
#include "page_slot_snapshot.hpp"
#include "page_slot_type.hpp"
#include "panel_type.hpp"
#include "parameter.hpp"
#include "ui_renderer.hpp"
#include "utils.hpp"

namespace PanelRenderer {

static void ParsePageSlot(RtosPayload_PageSlotRender& rtos_payload_page_slot,
                          PageSlotSnapshotVariant& page_slot_snapshot_variant) {
  PageSlotType type = Utils::FromRtosEnumValue<PageSlotType>(
      rtos_payload_page_slot.rtos_enum_value_page_slot_type);
  if (type == PageSlotType::MENU) {
    MenuIconEncoding menu_icon_encoding =
        Utils::FromRtosEnumValue<MenuIconEncoding>(
            rtos_payload_page_slot.data.menu
                .rtos_enum_value16_menu_icon_encoding);
    page_slot_snapshot_variant = (MenuSlotSnapshot){
        .menu_icon_encoding = menu_icon_encoding,
        .label = rtos_payload_page_slot.data.menu.label,
    };
  } else if (type == PageSlotType::PARAMETER) {
    page_slot_snapshot_variant = (ParameterSlotSnapshot){
        .parameter = ParameterModel::Parameter(
            rtos_payload_page_slot.data.parameter.rtos_parameter_copy),
        .label = rtos_payload_page_slot.data.parameter.label,
    };
  } else {
    page_slot_snapshot_variant = std::monostate{};
  }
}

static void DrawSlotPanel(RtosPayload_SlotPanel& panel) {
  UiRenderer::DrawPanelHeader(
      panel.label,
      PageNavigationBitset(panel.rtos_enum_value_page_navigation_bitset));
  for (std::size_t i = 0; i < DISPLAY_PAGE_SLOT_COUNT; ++i) {
    PageSlotSnapshotVariant slot;
    ParsePageSlot(panel.page_slots[i], slot);
    UiRenderer::DrawPageSlot(slot, static_cast<SlotIndex>(i));
  }
}

static void DrawHomePanel(const RtosPayload_HomePanel& panel) {
  UiRenderer::DrawPanelHeader("HOME", PageNavigationBitset(0));
  UiRenderer::DrawTempo(panel.bpm);
}

void Draw(RtosPayload_PanelRender& panel) {
  Gmg12864::Driver::GetInstance().clearBuffer();
  PanelType type =
      Utils::FromRtosEnumValue<PanelType>(panel.rtos_enum_panel_type);
  switch (type) {
    case PanelType::SLOT:
      DrawSlotPanel(panel.data.slot);
      break;
    case PanelType::HOME:
      DrawHomePanel(panel.data.home);
      break;
    default:
      break;
  }
}

}  // namespace PanelRenderer
