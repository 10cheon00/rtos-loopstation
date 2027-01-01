#include "parameter_updater.hpp"

#include <cstdbool>
#include <limits>

#include "fx_parameter_id.hpp"
#include "fx_parameter_store.hpp"
#include "knob_to_parameter_map.hpp"
#include "parameter_id.hpp"
#include "slot_index.hpp"
#include "system_parameter_store.hpp"
#include "track_parameter_store.hpp"

namespace ParameterUpdater {

template <typename Handler>
struct ParameterRefUpdater {
  FxSelection& fx_selection;
  TrackIndex track_index;
  Handler& handler;

  void operator()(const SystemParameterRef& ref) {
    Store::SystemParameterStore::GetInstance().WithParameterLocked(ref.id,
                                                                   handler);
  }

  void operator()(const FxParameterRef& ref) {
    Store::FxParameterStore::GetInstance().WithParameterLocked(
        fx_selection.section, fx_selection.slot, ref.id, handler);
  }

  void operator()(const TrackParameterRef& ref) {
    Store::TrackParameterStore::GetInstance().WithParameterLocked(
        track_index, ref.id, handler);
  }

  void operator()(const std::monostate&) {
    // NOP;
  }
};

template <typename Handler>
static void ModifyParameterInPageWithId(FxSelection& fx_selection,
                                        TrackIndex track_index,
                                        Page& current_page, SlotIndex index,
                                        Handler handler);

std::optional<FxSelection> GetFxSelectionOrNulloptFromButtonEvent(
    ButtonEvent& event) {
  switch (event.id) {
    case ButtonId::IFX_A_TOGGLE:
      return FxSelection{Fx::Section::IFX, Fx::Slot::A};
    case ButtonId::IFX_B_TOGGLE:
      return FxSelection{Fx::Section::IFX, Fx::Slot::B};
    case ButtonId::IFX_C_TOGGLE:
      return FxSelection{Fx::Section::IFX, Fx::Slot::C};
    case ButtonId::TFX_A_TOGGLE:
      return FxSelection{Fx::Section::TFX, Fx::Slot::A};
    case ButtonId::TFX_B_TOGGLE:
      return FxSelection{Fx::Section::TFX, Fx::Slot::B};
    case ButtonId::TFX_C_TOGGLE:
      return FxSelection{Fx::Section::TFX, Fx::Slot::C};
    default:
      return std::nullopt;
  }
}

/**
 * ADC입력은 16비트 해상도의 반환값을 파라미터 자료형에 맞도록 스케일한다.
 * 이 입력을 곧바로 FX 파라미터에 적용하지 않고 별도의 파라미터에 저장한다음,
 * 저장된 값을 FX 파라미터에 적용한다.
 */
void Update(AdcConversionEvent& event) {
  constexpr const EnumMap<KnobId, TrackIndex> KNOB_TO_TRACK_INDEX_MAP = {
      {KnobId::TRACK_1_VOLUME_FADER, TrackIndex::ONE},
      {KnobId::TRACK_2_VOLUME_FADER, TrackIndex::TWO},
      {KnobId::TRACK_3_VOLUME_FADER, TrackIndex::THREE},
      {KnobId::TRACK_4_VOLUME_FADER, TrackIndex::FOUR},
      {KnobId::TRACK_5_VOLUME_FADER, TrackIndex::FIVE},
  };

  switch (event.id) {
    case KnobId::IFX:
    case KnobId::TFX:
      // TODO:
      // Fx에 관련된 노브인데 시스템 파라미터 저장소에 업데이트중임...
      Store::SystemParameterStore::GetInstance().WithParameterLocked(
          KnobToParameterMap::Get(event.id),
          [adc_value = event.adc_value](ParameterModel::Parameter& parameter) {
            auto& knob_value =
                parameter.GetValue<ParameterModel::UnsignedRangeValue>();
            parameter.Set(Utils::MapRangeLinear(
                adc_value, std::numeric_limits<std::uint16_t>::min(),
                std::numeric_limits<std::uint16_t>::max(), knob_value.min,
                knob_value.max));
          });
      break;
    case KnobId::TRACK_1_VOLUME_FADER:
    case KnobId::TRACK_2_VOLUME_FADER:
    case KnobId::TRACK_3_VOLUME_FADER:
    case KnobId::TRACK_4_VOLUME_FADER:
    case KnobId::TRACK_5_VOLUME_FADER:
      Store::TrackParameterStore::GetInstance().WithParameterLocked(
          KNOB_TO_TRACK_INDEX_MAP[event.id], Track::ParameterId::PLAY_LEVEL,
          [adc_value = event.adc_value](ParameterModel::Parameter& parameter) {
            auto& knob_value =
                parameter.GetValue<ParameterModel::UnsignedRangeValue>();
            parameter.Set(Utils::MapRangeLinear(
                adc_value, std::numeric_limits<std::uint16_t>::min(),
                std::numeric_limits<std::uint16_t>::max(), knob_value.min,
                knob_value.max));
          });
      break;
    default:
      break;
  }
}

void Update(FxSelection& fx_selection, TrackIndex track_index, Page& current_page,
            EncoderRotationEvent& event) {
  ModifyParameterInPageWithId(
      fx_selection, track_index, current_page, Utils::ToSlotIndex(event.id),
      [&event = event](auto& parameter) { parameter.Add(event.delta); });
}

void Update(FxSelection& fx_selection, TrackIndex track_index, Page& current_page,
            ButtonEvent& event) {
  // 엔코더 버튼인 경우에 파라미터를 수정... ToSlotIndex에서 엔코더 버튼인지
  // 판단하므로 추가 코드 없음
  ModifyParameterInPageWithId(fx_selection, track_index, current_page,
                              Utils::ToSlotIndex(event.id),
                              [](auto& parameter) { parameter.Toggle(); });
}

template <typename Handler>
static void ModifyParameterInPageWithId(FxSelection& fx_selection,
                                        TrackIndex track_index,
                                        Page& current_page, SlotIndex index,
                                        Handler handler) {
  PageSlotVariant& page_slot_variant = current_page.GetAt(index);
  if (auto* parameter_slot = std::get_if<ParameterSlot>(&page_slot_variant)) {
    const ParameterRef parameter_ref = parameter_slot->GetParameterRef();

    std::visit(
        ParameterRefUpdater<Handler>{fx_selection, track_index, handler},
        parameter_ref);
  }
}

void ToggleFxStateFromFxSelection(FxSelection& fx_selection) {
  Store::FxParameterStore::GetInstance().WithParameterLocked(
      fx_selection.section, fx_selection.slot,
      Fx::ParameterId::FX_SYSTEM_FX_STATE,
      [](auto& fx_state_parameter) { fx_state_parameter.Toggle(); });
}

}  // namespace ParameterUpdater
