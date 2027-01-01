#include "event_snapshot_updater.hpp"

#include <cstdbool>
#include <cstdio>

#include "audio_messages.h"
#include "display_messages.h"
#include "fx_parameter_store.hpp"
#include "panel_type.hpp"
#include "parameter_id.hpp"
#include "parameter_value.hpp"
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
  // TODO: 패널 종류에 따라 if-else로 처리하는 것 개선하기
  if (params.ui_state.GetId() == UiStateMachine::Id::HOME) {
    payload.rtos_enum_panel_type = Utils::ToRtosEnumValue(PanelType::HOME);
    payload.data.home = {.bpm = params.master_bpm};
    return true;
  }

  payload.rtos_enum_panel_type = Utils::ToRtosEnumValue(PanelType::SLOT);
  auto& slot = payload.data.slot;
  snprintf(slot.label, DISPLAY_PANEL_LABEL_CAPACITY, "%s",
           params.ui_state.GetLabel());
  slot.rtos_enum_value_page_navigation_bitset =
      params.ui_state.GetPageNavigationBitset().ToRtosEnumValue();
  for (SlotIndex slot_index : SlotIndexArray) {
    if (!std::visit(
            PageSlotPayloadUpdater{
                slot.page_slots[static_cast<std::size_t>(slot_index)],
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

void UpdateAudioEventSnapshot(RtosMessage_AudioEventSnapshot& snapshot) {
  std::size_t i = 0;
  for (TrackIndex track_index : TrackIndexArray) {
    auto track_play_level = std::get<ParameterModel::UnsignedRangeValue>(
        Store::TrackParameterStore::GetInstance()
            .Get(track_index, Track::ParameterId::PLAY_LEVEL)
            .GetValueVariant());
    snapshot.rtos_parameter_track_volumes[i] = track_play_level.current;
    i++;
  }
}

}  // namespace EventSnapshotUpdater
