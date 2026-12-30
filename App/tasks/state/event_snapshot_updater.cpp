#include "event_snapshot_updater.hpp"

#include <cstdbool>
#include <cstdio>

#include "audio_messages.h"
#include "display_messages.h"
#include "fx_parameter_store.hpp"
#include "parameter_id.hpp"
#include "parameter_value.hpp"
#include "rtos_enum_value.h"
#include "system_parameter_store.hpp"
#include "track_parameter_store.hpp"
#include "utils.hpp"

namespace EventSnapshotUpdater {

struct ParameterPayloadUpdater {
  RtosParameterCopy& rtos_parameter_copy;
  ParameterUpdater::FxSelection fx_selection;
  TrackIndex selected_track_index;

  bool operator()(SystemParameterRef& ref) {
    bool copied = false;
    Store::SystemParameterStore::GetInstance().WithParameterLocked(
        ref.id, [this, &copied](auto& parameter) {
          parameter.ToRtosParameterCopy(rtos_parameter_copy);
          copied = true;
        });
    return copied;
  }

  bool operator()(FxParameterRef& ref) {
    bool copied = false;
    Store::FxParameterStore::GetInstance().WithParameterLocked(
        fx_selection.section, fx_selection.slot, ref.id,
        [this, &copied](auto& fx_parameter) {
          fx_parameter.ToRtosParameterCopy(rtos_parameter_copy);
          copied = true;
        });
    return copied;
  }

  bool operator()(TrackParameterRef& ref) {
    bool copied = false;
    Store::TrackParameterStore::GetInstance().WithParameterLocked(
        selected_track_index, ref.id, [this, &copied](auto& track_parameter) {
          track_parameter.ToRtosParameterCopy(rtos_parameter_copy);
          copied = true;
        });
    return copied;
  }

  bool operator()(std::monostate&) {
    rtos_parameter_copy.rtos_enum_value_parameter_type =
        Utils::ToRtosEnumValue(ParameterType::NONE);
    return true;
  }
};

struct PageSlotPayloadUpdater {
  RtosPayload_PageSlotRender& page_slot_payload;
  ParameterUpdater::FxSelection fx_selection;
  TrackIndex selected_track_index;

  bool operator()(MenuSlot& slot) {
    page_slot_payload.rtos_enum_value_page_slot_type =
        Utils::ToRtosEnumValue(PageSlotType::MENU);

    page_slot_payload.data.menu = {
        .rtos_enum_value16_menu_icon_encoding =
            Utils::ToRtosEnumValue(slot.GetIconEncoding()),
        .label = slot.GetLabel(),
    };
    return true;
  }

  bool operator()(ParameterSlot& slot) {
    page_slot_payload.rtos_enum_value_page_slot_type =
        Utils::ToRtosEnumValue(PageSlotType::PARAMETER);

    page_slot_payload.data.parameter.label = slot.GetLabel();

    return std::visit(
        ParameterPayloadUpdater{
            page_slot_payload.data.parameter.rtos_parameter_copy, fx_selection,
            selected_track_index},
        slot.GetParameterRef());
  }

  bool operator()(PageSlot&) {
    page_slot_payload.rtos_enum_value_page_slot_type =
        Utils::ToRtosEnumValue(PageSlotType::NONE);
    return true;
  }
};

static constexpr std::array<ParameterModel::Id, TRACK_COUNT> track_volume_ids =
    {ParameterModel::Id::TRACK_1_VOLUME, ParameterModel::Id::TRACK_2_VOLUME,
     ParameterModel::Id::TRACK_3_VOLUME, ParameterModel::Id::TRACK_4_VOLUME,
     ParameterModel::Id::TRACK_5_VOLUME};

static bool FillPanelRenderPayload(RtosPayload_PanelRender& payload,
                                   const DisplaySnapshotParams& params);

static bool FillDisplaySnapshotLedRenderPayload(
    RtosPayload_LedRender& led,
    const TrackStateMachine::TrackIdArray& track_ids);

void UpdateDisplaySnapshot(RtosMessage_DisplaySnapshot& last_snapshot,
                           const DisplaySnapshotParams params) {
  RtosMessage_DisplaySnapshot snapshot = {};
  // 저장소 조회가 실패하는 경우 마지막으로 보냈던 스냅샷을 재사용

  bool is_panel_payload_filled = FillPanelRenderPayload(snapshot.panel, params);
  bool is_led_paylaod_filled =
      FillDisplaySnapshotLedRenderPayload(snapshot.led, params.track_ids);

  if (is_panel_payload_filled && is_led_paylaod_filled) {
    last_snapshot = snapshot;
  }
}

static bool FillPanelRenderPayload(RtosPayload_PanelRender& payload,
                                   const DisplaySnapshotParams& params) {
  payload.rtos_enum_value_ui_state =
      Utils::ToRtosEnumValue(params.ui_state.GetId());
  snprintf(payload.label, DISPLAY_PANEL_LABEL_CAPACITY, "%s",
           params.ui_state.GetLabel());
  payload.rtos_enum_value_page_navigation_bitset =
      params.ui_state.GetPageNavigationBitset().ToRtosEnumValue();
  for (SlotIndex slot_index : SlotIndexArray) {
    if (!std::visit(
            PageSlotPayloadUpdater{
                payload.page_slots[static_cast<std::size_t>(slot_index)],
                params.fx_selection, params.selected_track_index},
            params.ui_state.GetCurrentPage().GetAt(slot_index))) {
      return false;
    }
  }
  return true;
}

static bool FillDisplaySnapshotLedRenderPayload(
    RtosPayload_LedRender& led,
    const TrackStateMachine::TrackIdArray& track_ids) {
  if (!Store::FxParameterStore::GetInstance().GetFxStates(led.ifx_states,
                                                          led.tfx_states)) {
    return false;
  }

  for (std::size_t i = 0; i < track_ids.size(); i++) {
    led.rtos_enum_value_track_states[i] = Utils::ToRtosEnumValue(track_ids[i]);
  }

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
