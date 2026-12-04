#include "event_snapshot_updater.hpp"

#include <cstdbool>

#include "audio_messages.h"
#include "display_messages.h"
#include "parameter_id.hpp"
#include "parameter_value.hpp"
#include "rtos_enum_value.h"
#include "system_parameter_store.hpp"
#include "utils.hpp"

namespace EventSnapshotUpdater {

static constexpr ParameterModel::Id track_volume_ids[5] = {
    ParameterModel::Id::TRACK_1_VOLUME, ParameterModel::Id::TRACK_2_VOLUME,
    ParameterModel::Id::TRACK_3_VOLUME, ParameterModel::Id::TRACK_4_VOLUME,
    ParameterModel::Id::TRACK_5_VOLUME};

static bool FillPanelRenderPayload(RtosPayload_PanelRender& payload);
// static void SetUiStateIdInPanelRenderPayload(
//     RtosEnumValue& rtos_enum_value_ui_state_id);
// static void SetPageNavigationBitsetInPanelRenderPayload(
//     RtosEnumValue& rtos_enum_value_page_navigation_bitset);
// static TaskStatus CopyPanelSlotsToPanelRenderPayload(
//     RtosPayload_PageSlotRender (&page_slots)[4]);
// static void SetPanelRenderPayloadPageSlotType(
//     RtosPayload_PageSlotRender& payload, PageSlotVariant& slot);
// static void FillPanelRenderPayloadMenu(RtosPayload_PageSlotRender& payload,
//                                        MenuSlot& slot);
// static TaskStatus FillPanelRenderPayloadParameter(
//     RtosPayload_PageSlotRender& payload, ParameterSlot& slot);
// static TaskStatus FillPanelRenderPayloadSystemParameter(
//     RtosPayload_PageSlotRender& payload, ParameterSlot& slot);
// static TaskStatus FillPanelRenderPayloadFxParameter(
//     RtosPayload_PageSlotRender& payload, ParameterSlot& slot);
// static TaskStatus FillPanelRenderPayloadNoneParameter(
//     RtosPayload_PageSlotRender& payload, ParameterSlot& slot);
static bool FillDisplaySnapshotLedRenderPayload(RtosPayload_LedRender& led);

// TODO:
// 디스플레이 스냅샷 생성 코드의 의존성을 낮추기
void UpdateDisplaySnapshot(RtosMessage_DisplaySnapshot& last_snapshot) {
  RtosMessage_DisplaySnapshot snapshot = {};
  // 저장소 조회가 실패하는 경우 마지막으로 보냈던 스냅샷을 재사용

  bool is_panel_payload_filled = FillPanelRenderPayload(snapshot.panel);
  bool is_led_paylaod_filled =
      FillDisplaySnapshotLedRenderPayload(snapshot.led);

  if (is_panel_payload_filled && is_led_paylaod_filled) {
    last_snapshot = snapshot;
  }
}

// static void MakeEmptyDisplaySnapshot(RtosMessage_DisplaySnapshot& snapshot) {
//   snapshot.panel.rtos_enum_value_ui_state =
//       Utils::ToRtosEnumValue(UiStateMachine::Id::NONE);
//   snapshot.panel.rtos_enum_value_page_navigation_bitset =
//       PageNavigationBitset{}.ToRtosEnumValue();
//   for (auto& slot : snapshot.panel.page_slots) {
//     slot.rtos_enum_value_page_slot_type =
//         Utils::ToRtosEnumValue(PageSlotType::NONE);
//     slot.data.parameter.rtos_parameter_copy.rtos_enum_value_parameter_type =
//         Utils::ToRtosEnumValue(ParameterType::NONE);
//     slot.data.parameter.label = "";
//   }
//   for (uint8_t i = 0; i < 3; i++) {
//     snapshot.led.ifx_states[i] = false;
//     snapshot.led.tfx_states[i] = false;
//   }
//   for (auto& state : snapshot.led.rtos_enum_value_track_states) {
//     state = Utils::ToRtosEnumValue(TrackStateMachine::Id::NONE);
//   }
// }

static bool FillPanelRenderPayload(RtosPayload_PanelRender& payload) {
  //   SetUiStateIdInPanelRenderPayload(payload.rtos_enum_value_ui_state);
  //   const auto& label =
  //   context.ui_state_machine.GetCurrentState()->GetLabel();
  //   std::snprintf(payload.label, sizeof(payload.label), "%s", label.data());
  //   SetPageNavigationBitsetInPanelRenderPayload(
  //       payload.rtos_enum_value_page_navigation_bitset);
  //   return CopyPanelSlotsToPanelRenderPayload(payload.page_slots);
  return true;
}

// static void SetUiStateIdInPanelRenderPayload(
//    RtosEnumValue& rtos_enum_value_ui_state_id) {
//   rtos_enum_value_ui_state_id = Utils::ToRtosEnumValue(
//       context.ui_state_machine.GetCurrentState()->GetId());
// }

// static void SetPageNavigationBitsetInPanelRenderPayload(
//     RtosEnumValue& rtos_enum_value_page_navigation_bitset) {
//   PageNavigationBitset bitset;
//   if (context.ui_state_machine.GetCurrentState()->CanDecreasePageIndex()) {
//     bitset |= PageNavigation::LEFT_ARROW;
//   }
//   if (context.ui_state_machine.GetCurrentState()->CanIncreasePageIndex()) {
//     bitset |= PageNavigation::RIGHT_ARROW;
//   }
//   rtos_enum_value_page_navigation_bitset = bitset.ToRtosEnumValue();
// }

// static TaskStatus CopyPanelSlotsToPanelRenderPayload(
//     RtosPayload_PageSlotRender (&page_slots)[4]) {
//   Page& page = context.ui_state_machine.GetCurrentState()->GetCurrentPage();
//   for (std::uint8_t i = 0; i < static_cast<std::uint8_t>(SlotIndex::COUNT);
//        i++) {
//     SlotIndex slot_index = static_cast<SlotIndex>(i);
//     PageSlotVariant& slot = page.GetAt(slot_index);
//     SetPanelRenderPayloadPageSlotType(page_slots[i], slot);

//     if (std::holds_alternative<MenuSlot>(slot)) {
//       FillPanelRenderPayloadMenu(page_slots[i], std::get<MenuSlot>(slot));
//     } else if (std::holds_alternative<ParameterSlot>(slot)) {
//       if (FillPanelRenderPayloadParameter(
//               page_slots[i], std::get<ParameterSlot>(slot)) !=
//               TASK_STATUS_OK) {
//         return TASK_STATUS_ERROR;
//       }
//     }
//   }
//   return TASK_STATUS_OK;
// }

// static void SetPanelRenderPayloadPageSlotType(
//     RtosPayload_PageSlotRender& payload, PageSlotVariant& slot) {
//   payload.rtos_enum_value_page_slot_type =
//       Utils::ToRtosEnumValue(GetPageSlotType(slot));
// }

// static void FillPanelRenderPayloadMenu(RtosPayload_PageSlotRender& payload,
//                                        MenuSlot& slot) {
//   payload.data.menu = (RtosPayload_MenuRender){
//       .rtos_enum_value16_menu_icon_encoding =
//           Utils::ToRtosEnumValue(slot.GetIconEncoding()),
//       .label = slot.GetLabel()};
// }

// static TaskStatus FillPanelRenderPayloadParameter(
//     RtosPayload_PageSlotRender& payload, ParameterSlot& slot) {
//   if (std::holds_alternative<SystemParameterRef>(slot.GetParameterRef())) {
//     return FillPanelRenderPayloadSystemParameter(payload, slot);
//   } else if (std::holds_alternative<FxParameterRef>(slot.GetParameterRef()))
//   {
//     return FillPanelRenderPayloadFxParameter(payload, slot);
//   } else {
//     return FillPanelRenderPayloadNoneParameter(payload, slot);
//   }
// }

// static TaskStatus FillPanelRenderPayloadSystemParameter(
//     RtosPayload_PageSlotRender& payload, ParameterSlot& slot) {
//   bool copied = false;
//   SystemParameterRef& system_parameter_ref =
//       std::get<SystemParameterRef>(slot.GetParameterRef());
//   Store::SystemParameterStore::GetInstance().WithParameterLocked(
//       system_parameter_ref.id,
//       [&rtos_parameter_copy = payload.data.parameter.rtos_parameter_copy,
//        &copied](auto& parameter) {
//         parameter.ToRtosParameterCopy(rtos_parameter_copy);
//         copied = true;
//       });
//   payload.data.parameter.label = slot.GetLabel();
//   if (!copied) {
//     return TASK_STATUS_ERROR;
//   }
//   return TASK_STATUS_OK;
// }

// static TaskStatus FillPanelRenderPayloadFxParameter(
//     RtosPayload_PageSlotRender& payload, ParameterSlot& slot) {
//   bool copied = false;
//   FxParameterRef& fx_parameter_ref =
//       std::get<FxParameterRef>(slot.GetParameterRef());
//   Fx::ParameterId fx_parameter_id = fx_parameter_ref.id;
//   Store::FxParameterStore::GetInstance().WithParameterLocked(
//       context.fx_selection.section, context.fx_selection.slot,
//       fx_parameter_id,
//       [&rtos_parameter_copy = payload.data.parameter.rtos_parameter_copy,
//        &copied](auto& fx_parameter) {
//         fx_parameter.ToRtosParameterCopy(rtos_parameter_copy);
//         copied = true;
//       });
//   payload.data.parameter.label = slot.GetLabel();
//   if (!copied) {
//     return TASK_STATUS_ERROR;
//   }
//   return TASK_STATUS_OK;
// }

// static TaskStatus FillPanelRenderPayloadNoneParameter(
//     RtosPayload_PageSlotRender& payload, ParameterSlot& slot) {
//   payload.data.parameter.rtos_parameter_copy.rtos_enum_value_parameter_type =
//       Utils::ToRtosEnumValue(ParameterType::NONE);
//   payload.data.parameter.label = slot.GetLabel();
//   return TASK_STATUS_OK;
// }

static bool FillDisplaySnapshotLedRenderPayload(RtosPayload_LedRender& led) {
  //   bool success = Store::FxParameterStore::GetInstance().GetFxStates(
  //       led.ifx_states, led.tfx_states);

  //   for (std::size_t i = 0; i < context.track_entries.size(); i++) {
  //     led.rtos_enum_value_track_states[i] = Utils::ToRtosEnumValue(
  //         context.track_entries[i].state_machine.GetCurrentState()->GetId());
  //   }
  //   if (!success) {
  //     return TASK_STATUS_ERROR;
  //   }
  //   return TASK_STATUS_OK;
  return true;
}

void UpdateAudioEventSnapshot(RtosMessage_AudioEventSnapshot& snapshot,
                              TrackStateMachine::TrackIdArray& track_ids) {
  for (std::size_t i = 0; i < track_ids.size(); i++) {
    ParameterModel::UnsignedRangeValue track_volume =
        std::get<ParameterModel::UnsignedRangeValue>(
            Store::SystemParameterStore::GetInstance()
                .Get(track_volume_ids[i])
                .GetValueVariant());  // 볼륨값은 상태 관리 태스크에서만
                                      // 수정하므로 뮤텍스 없이 직접 수정
    snapshot.rtos_parameter_track_volumes[i] = track_volume.current;
  }
}

}  // namespace EventSnapshotUpdater
