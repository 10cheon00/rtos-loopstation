#include "state_task.h"

#include <algorithm>
#include <cstdio>
#include <variant>

#include "app.h"
#include "audio_config.hpp"
#include "audio_messages.h"
#include "button_state.hpp"
#include "button_to_track_action_map.hpp"
#include "cmsis_os2.h"
#include "display_messages.h"
#include "encoder_id.hpp"
#include "fx_page_group_map.hpp"
#include "fx_parameter_store.hpp"
#include "knob_id.hpp"
#include "knob_to_parameter_map.hpp"
#include "mcp23017.hpp"
#include "mutable_enum_map.hpp"
#include "page_navigation_bitset.hpp"
#include "parameter_enum_value.hpp"
#include "parameter_updater.hpp"
#include "queue.h"
#include "state_event_type.hpp"
#include "state_event_variant.hpp"
#include "state_initparams.h"
#include "state_messages.h"
#include "state_task_context.hpp"
#include "system_init_event_flag.hpp"
#include "system_parameter_store.hpp"
#include "timers.h"
#include "track_start_mode.hpp"
#include "track_state.hpp"
#include "track_state_id.hpp"
#include "track_state_machine.hpp"
#include "track_state_machine_context.hpp"
#include "track_state_transition_condition.hpp"
#include "ui_state_machine.hpp"
#include "ui_state_map.hpp"
#include "ui_state_navigation_tree.hpp"
#include "ui_transition_map.hpp"
#include "utils.hpp"

#define MASTER_BPM_MIN 60.0
#define MASTER_BPM_MAX 240.0

static StateTaskContext context;

static void MakeEmptyDisplaySnapshot(RtosMessage_DisplaySnapshot& snapshot);
static void Run(void);
static TaskStatus ParseStateEvent(RtosMessage_StateEvent& state_event,
                                  StateEventVariant& state_event_variant);
static void HandleStateEvent(StateEventVariant& state_event_variant);
static void HandleButtonEvent(ButtonEvent& button_event);
static bool IsButtonPressedEvent(ButtonEvent& button_event);
static void DispatchButtonEventToUiStateMachine(ButtonEvent& event);
static void TryChangePageIndex(ButtonId id);
static void TryTransitionUiStateMachine(ButtonId id);
static void DispatchButtonEventToTrackStateMachine(ButtonEvent& event);
static TrackStateMachine::TransitionCondition GetTrackStateTransitionCondition(
    const TrackEntry& my_track_entry);
static void TransitionTrackStateMachine(
    TrackEntry& track_entry, TrackStateMachine::ActionId action_id,
    TrackStateMachine::TransitionCondition transition_condition);
static void TransitionRecordingOrOverdubbingTrackTo(
    TrackStateMachine::Id next_state_id);
static bool IsTrackStoppedOrIdle(const TrackEntry& entry);
static void CalculateMasterBpm();
static void TryStartLoopQuantizationTimer(
    const TrackEntry& entry, TrackStateMachine::ActionId action_id,
    TrackStateMachine::TransitionCondition transition_condition);
static TickType_t GetTicksUntilNextBeat();
static bool IsButtonHoldEventOrDoubleTapEvent(ButtonEvent& button_event);
static void HandleEncoderRotationEvent(
    EncoderRotationEvent& encoder_rotation_event);
static void UpdateFxEditPanel();
static void HandleAdcConversionEvent(AdcConversionEvent& adc_conversion_event);
static void HandleLoopQuantizationEvent(
    LoopQuantizationEvent& loop_quantization_event);
// TODO:
// 단순 스냅샷 생성 함수들을 하위 모듈 파일로 이동시키기
static void UpdateAudioEventSnapshotMailbox();
static TaskStatus UpdateDisplaySnapshotMailbox();
static TaskStatus FillPanelRenderPayload(RtosPayload_PanelRender& payload);
static void SetUiStateIdInPanelRenderPayload(
    RtosEnumValue& rtos_enum_value_ui_state_id);
static void SetPageNavigationBitsetInPanelRenderPayload(
    RtosEnumValue& rtos_enum_value_page_navigation_bitset);
static TaskStatus CopyPanelSlotsToPanelRenderPayload(
    RtosPayload_PageSlotRender (&page_slots)[4]);
static void SetPanelRenderPayloadPageSlotType(
    RtosPayload_PageSlotRender& payload, PageSlotVariant& slot);
static void FillPanelRenderPayloadMenu(RtosPayload_PageSlotRender& payload,
                                       MenuSlot& slot);
static TaskStatus FillPanelRenderPayloadParameter(
    RtosPayload_PageSlotRender& payload, ParameterSlot& slot);
static TaskStatus FillPanelRenderPayloadSystemParameter(
    RtosPayload_PageSlotRender& payload, ParameterSlot& slot);
static TaskStatus FillPanelRenderPayloadFxParameter(
    RtosPayload_PageSlotRender& payload, ParameterSlot& slot);
static TaskStatus FillPanelRenderPayloadNoneParameter(
    RtosPayload_PageSlotRender& payload, ParameterSlot& slot);
static TaskStatus FillDisplaySnapshotLedRenderPayload(
    RtosPayload_LedRender& led);

// TODO:
// 인자 검사 후 context를 초기화하는 로직을 context로 이동시키기
static int IsValidInitParams(const StateInitParams* params) {
  return (params != 0) && (params->state_event_queue != 0) &&
         (params->audio_event_snapshot_mailbox != 0) &&
         (params->display_snapshot_mailbox != 0) && (params->hi2c != NULL) &&
         (params->i2c_mutex != 0) && (params->system_init_event != 0) &&
         (params->loop_quantization_timer != 0);
}

void StateTask_LoopQuantizationTimerCallback(void* argument) {
  RtosMessage_StateEvent event = {
      .rtos_enum_value_state_event_type =
          Utils::ToRtosEnumValue(StateEventType::LOOP_QUANTIZATION),
      .payload = {.loop_quantization = {}}};
  BaseType_t higherPriorityTaskWoken = pdFALSE;
  xQueueSendFromISR((QueueHandle_t)context.state_event_queue, &event,
                    &higherPriorityTaskWoken);
}

void StateTask_Init(void* argument) {
  const StateInitParams* params = (const StateInitParams*)argument;

  if (!IsValidInitParams(params)) {
    for (;;) {
      osDelay(1);
    }
  }

  context.state_event_queue = params->state_event_queue;
  context.display_snapshot_mailbox = params->display_snapshot_mailbox;
  context.audio_event_snapshot_mailbox = params->audio_event_snapshot_mailbox;
  context.loop_quantization = {
      .timer = params->loop_quantization_timer,
  };
  context.system = {
      .beats_start_ticks = 0,
  };
  context.master_bpm = {
      .start_recording_ticks = 0,
      .bpm = 0,
  };

  MakeEmptyDisplaySnapshot(context.last_display_snapshot);
  xQueueOverwrite((QueueHandle_t)context.display_snapshot_mailbox,
                  &context.last_display_snapshot);

  const TrackButtonIdSet track_button_id_sets[5] = {
      {ButtonId::TRACK_1_PLAY_RECORD, ButtonId::TRACK_1_STOP},
      {ButtonId::TRACK_2_PLAY_RECORD, ButtonId::TRACK_2_STOP},
      {ButtonId::TRACK_3_PLAY_RECORD, ButtonId::TRACK_3_STOP},
      {ButtonId::TRACK_4_PLAY_RECORD, ButtonId::TRACK_4_STOP},
      {ButtonId::TRACK_5_PLAY_RECORD, ButtonId::TRACK_5_STOP},
  };
  for (uint8_t i = 0; i < TRACK_COUNT; i++) {
    context.track_entry[i].track_button_id_set = track_button_id_sets[i];
  }

  osEventFlagsWait(params->system_init_event, SystemInitEventFlag::Inited,
                   osFlagsWaitAll | osFlagsNoClear, osWaitForever);
  Run();
}

void Run(void) {
  RtosMessage_StateEvent state_event;
  osStatus_t os_status;
  TaskStatus task_status;
  StateEventVariant state_event_variant;
  for (;;) {
    // WaitForStateEvent
    os_status = osMessageQueueGet(context.state_event_queue, &state_event, NULL,
                                  osWaitForever);
    if (os_status == osOK) {
      task_status = ParseStateEvent(state_event, state_event_variant);
      if (task_status != TASK_STATUS_OK) {
        continue;
      }
      HandleStateEvent(state_event_variant);

      UpdateDisplaySnapshotMailbox();
      UpdateAudioEventSnapshotMailbox();
    }
  }
}

TaskStatus ParseStateEvent(RtosMessage_StateEvent& state_event,
                           StateEventVariant& state_event_variant) {
  const StateEventType type = Utils::FromRtosEnumValue<StateEventType>(
      state_event.rtos_enum_value_state_event_type);
  if (type == StateEventType::BUTTON) {
    state_event_variant = (ButtonEvent){
        .timestamp_ticks = state_event.payload.button.timestamp_ticks,
        .id = Utils::FromRtosEnumValue<ButtonId>(
            state_event.payload.button.rtos_enum_value_button_id),
        .state = Utils::FromRtosEnumValue<ButtonState>(
            state_event.payload.button.rtos_enum_value_button_state),
    };
  } else if (type == StateEventType::ENCODER_ROTATION) {
    state_event_variant = (EncoderRotationEvent){
        .timestamp_ticks = state_event.payload.encoder_rotation.timestamp_ticks,
        .id = Utils::FromRtosEnumValue<EncoderId>(
            state_event.payload.encoder_rotation.rtos_enum_value_encoder_id),
        .delta = state_event.payload.encoder_rotation.delta,
    };
  } else if (type == StateEventType::ADC_CONVERSION) {
    state_event_variant = (AdcConversionEvent){
        .id = Utils::FromRtosEnumValue<KnobId>(
            state_event.payload.adc_conversion.rtos_enum_value_knob_id),
        .adc_value = state_event.payload.adc_conversion.adc_value,
    };
  } else if (type == StateEventType::LOOP_QUANTIZATION) {
    state_event_variant = (LoopQuantizationEvent){};
  } else {
    return TASK_STATUS_ERROR;
  }
  return TASK_STATUS_OK;
}

static void HandleStateEvent(StateEventVariant& variant) {
  std::visit(
      [](auto& event) {
        using Event = std::decay_t<decltype(event)>;

        if constexpr (std::is_same_v<Event, ButtonEvent>) {
          HandleButtonEvent(event);
        } else if constexpr (std::is_same_v<Event, EncoderRotationEvent>) {
          HandleEncoderRotationEvent(event);
        } else if constexpr (std::is_same_v<Event, AdcConversionEvent>) {
          HandleAdcConversionEvent(event);
        } else if constexpr (std::is_same_v<Event, LoopQuantizationEvent>) {
          HandleLoopQuantizationEvent(event);
        }
      },
      variant);
}

static void HandleButtonEvent(ButtonEvent& event) {
  if (IsButtonPressedEvent(event)) {
    if (auto fx_selection =
            ParameterUpdater::GetFxSelectionOrNulloptFromButtonEvent(event)) {
      context.fx_selection = *fx_selection;
      ParameterUpdater::ToggleFxStateFromFxSelection(context.fx_selection);
    } else {
      Page& current_page =
          context.ui_state_machine.GetCurrentState().GetCurrentPage();
      ParameterUpdater::Update(context.fx_selection, current_page, event);
    }

    DispatchButtonEventToUiStateMachine(event);
    DispatchButtonEventToTrackStateMachine(event);
  } else if (IsButtonHoldEventOrDoubleTapEvent(event)) {
    for (auto& entry : context.track_entry) {
      if (event.id == entry.track_button_id_set.stop_id) {
        entry.state_machine.TryTransition(
            TrackStateMachine::ActionId::ENTER_RESET,
            TrackStateMachine::TransitionCondition::NONE);
        break;
      }
    }
  }
}

static bool IsButtonPressedEvent(ButtonEvent& event) {
  return event.state == ButtonState::PRESSED;
}

static void DispatchButtonEventToUiStateMachine(ButtonEvent& event) {
  TryChangePageIndex(event.id);
  TryTransitionUiStateMachine(event.id);
  if (context.ui_state_machine.GetCurrentState().GetId() ==
      UiStateMachine::Id::FX_EDIT) {
    UpdateFxEditPanel();
  }
}

static void TryChangePageIndex(ButtonId id) {
  if (id == ButtonId::LEFT) {
    context.ui_state_machine.GetCurrentState().DecreasePageIndex();
  } else if (id == ButtonId::RIGHT) {
    context.ui_state_machine.GetCurrentState().IncreasePageIndex();
  }
}

static void TryTransitionUiStateMachine(ButtonId id) {
  UiStateMachine::Id next_ui_state_id = UiStateMachine::Id::NONE;
  switch (id) {
    case ButtonId::EXIT:
      next_ui_state_id = UiStateNavigationTree_GetParent(
          context.ui_state_machine.GetCurrentState().GetId());
      break;
    case ButtonId::ENCODER_A_PUSH:
    case ButtonId::ENCODER_B_PUSH:
    case ButtonId::ENCODER_C_PUSH:
    case ButtonId::ENCODER_D_PUSH: {
      SlotIndex index = Utils::ToSlotIndex(id);
      PageSlotVariant& page_slot_variant =
          context.ui_state_machine.GetCurrentState().GetCurrentPage().GetAt(
              index);
      if (std::holds_alternative<MenuSlot>(page_slot_variant)) {
        next_ui_state_id = std::get<MenuSlot>(page_slot_variant).GetUiStateId();
      }
    } break;
    default:
      next_ui_state_id = UiTransitionMap::Get(id);
  }
  if (next_ui_state_id != UiStateMachine::Id::NONE) {
    context.ui_state_machine.TryTransition(next_ui_state_id);
  }
}

static void DispatchButtonEventToTrackStateMachine(ButtonEvent& event) {
  for (auto& entry : context.track_entry) {
    if (event.id == entry.track_button_id_set.play_record_id ||
        event.id == entry.track_button_id_set.stop_id) {
      TrackStateMachine::ActionId action_id =
          ButtonToTrackActionMap::Get(event.id);
      TrackStateMachine::TransitionCondition transition_condition =
          GetTrackStateTransitionCondition(entry);

      TransitionTrackStateMachine(entry, action_id, transition_condition);
    }
  }

  /**
   * 녹음 중인 트랙이 있으면 루프 싱크에 맞춰 정지, 다른 트랙은 바로 정지
   * 오버더빙 중인 트랙이 있으면 바로 정지
   * 녹음 예약중인 트랙은 IDLE로 돌아감
   *
   * 모든 트랙의 상태에 따라 정지 방법이 정해짐
   */
  if (event.id == ButtonId::ALL_START_STOP) {
    // 하나라도 재생 상태라면 모든 트랙 정지
    TrackStateMachine::ActionId action_id =
        TrackStateMachine::ActionId::ENTER_STOP;
    if (std::all_of(context.track_entry.begin(), context.track_entry.end(),
                    IsTrackStoppedOrIdle)) {
      // 모든 트랙이 정지 상태일 때 재생
      action_id = TrackStateMachine::ActionId::ENTER_RECORD_PLAY;
    }

    using Pair = std::pair<TrackEntry*, TrackStateMachine::TransitionCondition>;
    std::array<Pair, TRACK_COUNT> pairs;

    for (std::size_t i = 0; i < TRACK_COUNT; i++) {
      pairs[i].first = &context.track_entry[i];
      pairs[i].second =
          GetTrackStateTransitionCondition(context.track_entry[i]);
    }
    for (auto& pair : pairs) {
      if (pair.first->state_machine.GetCurrentState().GetId() !=
          TrackStateMachine::Id::IDLE) {
        TransitionTrackStateMachine(*pair.first, action_id, pair.second);
      }
    }
  }
}

static TrackStateMachine::TransitionCondition GetTrackStateTransitionCondition(
    const TrackEntry& my_track_entry) {
  constexpr uint8_t OTHER_TRACK_COUNT = TRACK_COUNT - 1;
  MutableEnumMap<TrackStateMachine::Id, std::uint8_t> other_track_id_counts;
  for (const TrackEntry& track_entry : context.track_entry) {
    if (&track_entry == &my_track_entry) {
      continue;
    }
    TrackStateMachine::Id id =
        track_entry.state_machine.GetCurrentState().GetId();
    other_track_id_counts[id]++;
  }

  if (other_track_id_counts[TrackStateMachine::Id::IDLE] == OTHER_TRACK_COUNT) {
    return TrackStateMachine::TransitionCondition::ALL_OTHER_TRACK_IDLE_TRACK;
  }
  if (other_track_id_counts[TrackStateMachine::Id::IDLE] +
          other_track_id_counts[TrackStateMachine::Id::STOPPED] ==
      OTHER_TRACK_COUNT) {
    return TrackStateMachine::TransitionCondition::ALL_OTHER_TRACK_IDLE_OR_STOPPED_TRACK;
  }
  if (other_track_id_counts[TrackStateMachine::Id::IDLE] +
          other_track_id_counts[TrackStateMachine::Id::STOPPED] +
          other_track_id_counts[TrackStateMachine::Id::PLAYING] ==
      OTHER_TRACK_COUNT) {
    return TrackStateMachine::TransitionCondition::OTHER_TRACK_PLAYING;
  }

  if (other_track_id_counts[TrackStateMachine::Id::IDLE] +
          other_track_id_counts[TrackStateMachine::Id::RECORDING] ==
      OTHER_TRACK_COUNT) {
    return TrackStateMachine::TransitionCondition::OTHER_TRACK_FIRST_RECORDING;
  }

  if (other_track_id_counts[TrackStateMachine::Id::RESERVED_RECORDING] +
          other_track_id_counts[TrackStateMachine::Id::RECORDING] +
          other_track_id_counts[TrackStateMachine::Id::RESERVED_PLAYING] +
          other_track_id_counts[TrackStateMachine::Id::RESERVED_STOPPING] ==
      1) {
    return TrackStateMachine::TransitionCondition::OTHER_TRACK_RECORDING;
  }

  if (other_track_id_counts[TrackStateMachine::Id::OVERDUBBING] == 1) {
    return TrackStateMachine::TransitionCondition::OTHER_TRACK_OVERDUBBING;
  }
  return TrackStateMachine::TransitionCondition::NONE;
}

static void TransitionTrackStateMachine(
    TrackEntry& track_entry, TrackStateMachine::ActionId action_id,
    TrackStateMachine::TransitionCondition transition_condition) {
  TrackStateMachine::Id id =
      track_entry.state_machine.GetCurrentState().GetId();
  TrackStateMachine::Id next_state_id =
      track_entry.state_machine.GetCurrentState().GetNextStateIdFrom(
          action_id, transition_condition);

  // TODO:
  // 루프 싱크 테스트 전까지 예약 상태를 건너뛰고 즉시 전이한다.
  // if (TrackStateMachine::IsReservation(next_state_id)) {
  //   TryStartLoopQuantizationTimer(track_entry, action_id,
  //   transition_condition);
  // }
  switch (next_state_id) {
    case TrackStateMachine::Id::RESERVED_RECORDING:
      next_state_id = TrackStateMachine::Id::RECORDING;
      break;
    case TrackStateMachine::Id::RESERVED_PLAYING:
      next_state_id = TrackStateMachine::Id::PLAYING;
      break;
    case TrackStateMachine::Id::RESERVED_STOPPING:
      next_state_id = TrackStateMachine::Id::STOPPED;
      break;
    case TrackStateMachine::Id::RESERVED_OVERDUBBING:
      next_state_id = TrackStateMachine::Id::OVERDUBBING;
      break;
    default:
      break;
  }

  if (id == TrackStateMachine::Id::IDLE) {
    if (transition_condition ==
        TrackStateMachine::TransitionCondition::OTHER_TRACK_FIRST_RECORDING) {
      // 최초 녹음 중인 트랙의 녹음을 끝내고 BPM 계산
      TransitionRecordingOrOverdubbingTrackTo(TrackStateMachine::Id::PLAYING);
      CalculateMasterBpm();
    } else if (transition_condition == TrackStateMachine::TransitionCondition::
                                           OTHER_TRACK_OVERDUBBING) {
      // 오버더빙 중인 트랙의 오버더빙을 끝내기
      TransitionRecordingOrOverdubbingTrackTo(TrackStateMachine::Id::RECORDING);
    }
  } else if (id == TrackStateMachine::Id::RECORDING &&
             transition_condition ==
                 TrackStateMachine::TransitionCondition::ALL_OTHER_TRACK_IDLE_TRACK) {
    // 최초 녹음 종료 시 BPM 계산
    CalculateMasterBpm();
  } else if (id == TrackStateMachine::Id::PLAYING &&
             transition_condition == TrackStateMachine::TransitionCondition::
                                         OTHER_TRACK_RECORDING) {
    // 루프 싱크 복구 시 RESERVED_PLAYING으로 전이한다.
    TransitionRecordingOrOverdubbingTrackTo(TrackStateMachine::Id::PLAYING);
  }

  // 모든 트랙이 Inactive일 때 이번 전이로 인해 트랙의 Id가 Inactive에서
  // Active로 바뀐다면 마디 시작 틱을 기록
  if (transition_condition ==
          TrackStateMachine::TransitionCondition::ALL_OTHER_TRACK_IDLE_OR_STOPPED_TRACK &&
      TrackStateMachine::IsInactive(id) &&
      TrackStateMachine::IsActive(next_state_id)) {
    context.system.beats_start_ticks = osKernelGetTickCount();
  }

  track_entry.state_machine.Transition(next_state_id);
}

static void TransitionRecordingOrOverdubbingTrackTo(
    TrackStateMachine::Id next_state_id) {
  TrackEntry* found_track = std::find_if(
      context.track_entry.begin(), context.track_entry.end(), [](auto& entry) {
        TrackStateMachine::Id id =
            entry.state_machine.GetCurrentState().GetId();
        return id == TrackStateMachine::Id::RECORDING ||
               id == TrackStateMachine::Id::OVERDUBBING;
      });
  if (found_track != nullptr) {
    found_track->state_machine.Transition(next_state_id);
  }
}

static void CalculateMasterBpm() {
  /**
   * bpm = beat * 60(s) / time, beat = {1, 2, 4, 8, ... }
   * 0.25초보다 긴 트랙을 녹음하게 되는 경우 허용 범위 내의 BPM을 무조건 찾게
   * 됨.
   * TODO:
   * 0.25초보다 짧은 트랙을 녹음하게 되는 경우 올바른 BPM 계산이 되지 않음
   * 이건 녹음 상태 전이 시 검사하기.
   */
  TickType_t elapsed_recording_ticks =
      osKernelGetTickCount() - context.master_bpm.start_recording_ticks;

  if (elapsed_recording_ticks < pdMS_TO_TICKS(TRACK_MIN_DURATION_MS)) {
    context.master_bpm.bpm = MASTER_BPM_MAX;
    return;
  }

  constexpr std::array<uint8_t, 6> beats = {1, 2, 4, 8, 16, 32};
  for (auto beat : beats) {
    float bpm = (float)(beat * pdMS_TO_TICKS(60000)) / elapsed_recording_ticks;
    if (MASTER_BPM_MIN <= bpm && MASTER_BPM_MAX >= bpm) {
      context.master_bpm.bpm = bpm;
      break;
    }
  }
}

static void TryStartLoopQuantizationTimer(
    const TrackEntry& entry, TrackStateMachine::ActionId action_id,
    TrackStateMachine::TransitionCondition transition_condition) {
  entry.state_machine.GetContext().transition_reservation = {
      .action_id = action_id,
      .transition_condition = transition_condition,
  };
  if (xTimerIsTimerActive((TimerHandle_t)context.loop_quantization.timer)) {
    TickType_t wait_ticks = GetTicksUntilNextBeat();
    osTimerStart(context.loop_quantization.timer, wait_ticks);
  }
}

static TickType_t GetTicksUntilNextBeat() {
  // ALL_OTHER_TRACK_IDLE_OR_STOPPED 조건에서 아무 트랙이나 최초로 PLAYING이나 RECORDING
  // 상태가 된 틱을 기억하고, BPM에 따라 한 마디의 길이를 틱으로 변환 후 다음
  // 마디가 시작되는 틱을 계산
  //
  // ex. bpm이 120이고, 현재 한 박의 0.3초 정도 재생중이면,
  // 다음 박의 시작까지 기다려야 할 0.2초 분량의 틱을 반환함.
  TickType_t now_ticks = osKernelGetTickCount();
  TickType_t total_beats_ticks =
      pdMS_TO_TICKS(context.master_bpm.bpm / 60.0 * 1000.0);
  TickType_t elapsed_beats_ticks =
      (now_ticks - context.system.beats_start_ticks) % total_beats_ticks;
  return now_ticks + total_beats_ticks - elapsed_beats_ticks;
}

static bool IsTrackStoppedOrIdle(const TrackEntry& entry) {
  return entry.state_machine.GetCurrentState().GetId() ==
             TrackStateMachine::Id::STOPPED ||
         entry.state_machine.GetCurrentState().GetId() ==
             TrackStateMachine::Id::IDLE;
}

static bool IsButtonHoldEventOrDoubleTapEvent(ButtonEvent& event) {
  return event.state == ButtonState::HOLD ||
         event.state == ButtonState::DOUBLE_TAP;
}

static void HandleEncoderRotationEvent(EncoderRotationEvent& event) {
  Page& current_page =
      context.ui_state_machine.GetCurrentState().GetCurrentPage();
  ParameterUpdater::Update(context.fx_selection, current_page, event);
  if (context.ui_state_machine.GetCurrentState().GetId() ==
      UiStateMachine::Id::FX_EDIT) {
    UpdateFxEditPanel();
  }
}

static void UpdateFxEditPanel() {
  Store::FxParameterStore::GetInstance().WithParameterLocked(
      context.fx_selection.section, context.fx_selection.slot,
      Fx::ParameterId::FX_SYSTEM_SELECTED_FX, [](auto& fx_parameter) {
        Fx::Type selected_fx = std::get<ParameterModel::FxSelectedFxEnumValue>(
                                   fx_parameter.GetValueVariant())
                                   .value;

        // 현재 fx_selection에 따라 페이지 그룹, 라벨을 업데이트함
        // 업데이트된 페이지 그룹과 라벨은 스냅샷에 복사되어 디스플레이 태스크에
        // 전달됨
        context.ui_state_machine.UpdatePanel(context.fx_selection.section,
                                             context.fx_selection.slot,
                                             selected_fx);
      });
}

static void HandleAdcConversionEvent(AdcConversionEvent& event) {
  ParameterUpdater::Update(event);
}

/**
 * 타이머에 의해 발생한 loop quantization(loop sync) 요청을 처리한다.
 */
static void HandleLoopQuantizationEvent(
    LoopQuantizationEvent& loop_quantization_event) {
  for (TrackEntry& track_entry : context.track_entry) {
    TrackStateMachine::TransitionReservation& transition_reservation =
        track_entry.state_machine.GetContext().transition_reservation;
    track_entry.state_machine.TryTransition(
        transition_reservation.action_id,
        transition_reservation.transition_condition);

    transition_reservation = {
        .action_id = TrackStateMachine::ActionId::NONE,
        .transition_condition = TrackStateMachine::TransitionCondition::NONE,
    };
  }
}

static TaskStatus UpdateDisplaySnapshotMailbox() {
  RtosMessage_DisplaySnapshot snapshot{};
  MakeEmptyDisplaySnapshot(snapshot);

  TaskStatus panel_copied = FillPanelRenderPayload(snapshot.panel);
  TaskStatus led_copied = FillDisplaySnapshotLedRenderPayload(snapshot.led);
  if (panel_copied == TASK_STATUS_OK && led_copied == TASK_STATUS_OK) {
    context.last_display_snapshot = snapshot;
  }

  xQueueOverwrite((QueueHandle_t)context.display_snapshot_mailbox,
                  &context.last_display_snapshot);
  return TASK_STATUS_OK;
}

static void MakeEmptyDisplaySnapshot(RtosMessage_DisplaySnapshot& snapshot) {
  snapshot.panel.rtos_enum_value_ui_state =
      Utils::ToRtosEnumValue(UiStateMachine::Id::NONE);
  snapshot.panel.rtos_enum_value_page_navigation_bitset =
      PageNavigationBitset{}.ToRtosEnumValue();
  for (auto& slot : snapshot.panel.page_slots) {
    slot.rtos_enum_value_page_slot_type =
        Utils::ToRtosEnumValue(PageSlotType::NONE);
    slot.data.parameter.rtos_parameter_copy.rtos_enum_value_parameter_type =
        Utils::ToRtosEnumValue(ParameterType::NONE);
    slot.data.parameter.label = "";
  }
  for (uint8_t i = 0; i < 3; i++) {
    snapshot.led.ifx_states[i] = false;
    snapshot.led.tfx_states[i] = false;
  }
  for (auto& state : snapshot.led.rtos_enum_value_track_states) {
    state = Utils::ToRtosEnumValue(TrackStateMachine::Id::NONE);
  }
}

static TaskStatus FillPanelRenderPayload(RtosPayload_PanelRender& payload) {
  SetUiStateIdInPanelRenderPayload(payload.rtos_enum_value_ui_state);
  const auto& label = context.ui_state_machine.GetCurrentState().GetLabel();
  std::snprintf(payload.label, sizeof(payload.label), "%s", label.data());
  SetPageNavigationBitsetInPanelRenderPayload(
      payload.rtos_enum_value_page_navigation_bitset);
  return CopyPanelSlotsToPanelRenderPayload(payload.page_slots);
}

static void SetUiStateIdInPanelRenderPayload(
    RtosEnumValue& rtos_enum_value_ui_state_id) {
  rtos_enum_value_ui_state_id = Utils::ToRtosEnumValue(
      context.ui_state_machine.GetCurrentState().GetId());
}

static void SetPageNavigationBitsetInPanelRenderPayload(
    RtosEnumValue& rtos_enum_value_page_navigation_bitset) {
  PageNavigationBitset bitset;
  if (context.ui_state_machine.GetCurrentState().CanDecreasePageIndex()) {
    bitset |= PageNavigation::LEFT_ARROW;
  }
  if (context.ui_state_machine.GetCurrentState().CanIncreasePageIndex()) {
    bitset |= PageNavigation::RIGHT_ARROW;
  }
  rtos_enum_value_page_navigation_bitset = bitset.ToRtosEnumValue();
}

static TaskStatus CopyPanelSlotsToPanelRenderPayload(
    RtosPayload_PageSlotRender (&page_slots)[4]) {
  Page& page = context.ui_state_machine.GetCurrentState().GetCurrentPage();
  for (std::uint8_t i = 0; i < static_cast<std::uint8_t>(SlotIndex::COUNT);
       i++) {
    SlotIndex slot_index = static_cast<SlotIndex>(i);
    PageSlotVariant& slot = page.GetAt(slot_index);
    SetPanelRenderPayloadPageSlotType(page_slots[i], slot);

    if (std::holds_alternative<MenuSlot>(slot)) {
      FillPanelRenderPayloadMenu(page_slots[i], std::get<MenuSlot>(slot));
    } else if (std::holds_alternative<ParameterSlot>(slot)) {
      if (FillPanelRenderPayloadParameter(
              page_slots[i], std::get<ParameterSlot>(slot)) != TASK_STATUS_OK) {
        return TASK_STATUS_ERROR;
      }
    }
  }
  return TASK_STATUS_OK;
}

static void SetPanelRenderPayloadPageSlotType(
    RtosPayload_PageSlotRender& payload, PageSlotVariant& slot) {
  payload.rtos_enum_value_page_slot_type =
      Utils::ToRtosEnumValue(GetPageSlotType(slot));
}

static void FillPanelRenderPayloadMenu(RtosPayload_PageSlotRender& payload,
                                       MenuSlot& slot) {
  payload.data.menu = (RtosPayload_MenuRender){
      .rtos_enum_value16_menu_icon_encoding =
          Utils::ToRtosEnumValue(slot.GetIconEncoding()),
      .label = slot.GetLabel()};
}

static TaskStatus FillPanelRenderPayloadParameter(
    RtosPayload_PageSlotRender& payload, ParameterSlot& slot) {
  if (std::holds_alternative<SystemParameterRef>(slot.GetParameterRef())) {
    return FillPanelRenderPayloadSystemParameter(payload, slot);
  } else if (std::holds_alternative<FxParameterRef>(slot.GetParameterRef())) {
    return FillPanelRenderPayloadFxParameter(payload, slot);
  } else {
    return FillPanelRenderPayloadNoneParameter(payload, slot);
  }
}

static TaskStatus FillPanelRenderPayloadSystemParameter(
    RtosPayload_PageSlotRender& payload, ParameterSlot& slot) {
  bool copied = false;
  SystemParameterRef& system_parameter_ref =
      std::get<SystemParameterRef>(slot.GetParameterRef());
  Store::SystemParameterStore::GetInstance().WithParameterLocked(
      system_parameter_ref.id,
      [&rtos_parameter_copy = payload.data.parameter.rtos_parameter_copy,
       &copied](auto& parameter) {
        parameter.ToRtosParameterCopy(rtos_parameter_copy);
        copied = true;
      });
  payload.data.parameter.label = slot.GetLabel();
  if (!copied) {
    return TASK_STATUS_ERROR;
  }
  return TASK_STATUS_OK;
}

static TaskStatus FillPanelRenderPayloadFxParameter(
    RtosPayload_PageSlotRender& payload, ParameterSlot& slot) {
  bool copied = false;
  FxParameterRef& fx_parameter_ref =
      std::get<FxParameterRef>(slot.GetParameterRef());
  Fx::ParameterId fx_parameter_id = fx_parameter_ref.id;
  Store::FxParameterStore::GetInstance().WithParameterLocked(
      context.fx_selection.section, context.fx_selection.slot, fx_parameter_id,
      [&rtos_parameter_copy = payload.data.parameter.rtos_parameter_copy,
       &copied](auto& fx_parameter) {
        fx_parameter.ToRtosParameterCopy(rtos_parameter_copy);
        copied = true;
      });
  payload.data.parameter.label = slot.GetLabel();
  if (!copied) {
    return TASK_STATUS_ERROR;
  }
  return TASK_STATUS_OK;
}

static TaskStatus FillPanelRenderPayloadNoneParameter(
    RtosPayload_PageSlotRender& payload, ParameterSlot& slot) {
  payload.data.parameter.rtos_parameter_copy.rtos_enum_value_parameter_type =
      Utils::ToRtosEnumValue(ParameterType::NONE);
  payload.data.parameter.label = slot.GetLabel();
  return TASK_STATUS_OK;
}

static TaskStatus FillDisplaySnapshotLedRenderPayload(
    RtosPayload_LedRender& led) {
  bool success = Store::FxParameterStore::GetInstance().GetFxStates(
      led.ifx_states, led.tfx_states);

  for (std::size_t i = 0; i < context.track_entry.size(); i++) {
    led.rtos_enum_value_track_states[i] = Utils::ToRtosEnumValue(
        context.track_entry[i].state_machine.GetCurrentState().GetId());
  }
  if (!success) {
    return TASK_STATUS_ERROR;
  }
  return TASK_STATUS_OK;
}

static void UpdateAudioEventSnapshotMailbox() {
  RtosMessage_AudioEventSnapshot audio_event_snapshot = {};

  ParameterModel::Id track_volume_ids[5] = {
      ParameterModel::Id::TRACK_1_VOLUME, ParameterModel::Id::TRACK_2_VOLUME,
      ParameterModel::Id::TRACK_3_VOLUME, ParameterModel::Id::TRACK_4_VOLUME,
      ParameterModel::Id::TRACK_5_VOLUME};
  for (std::size_t i = 0; i < context.track_entry.size(); i++) {
    audio_event_snapshot.rtos_enum_value_track_states[i] =
        Utils::ToRtosEnumValue(
            context.track_entry[i].state_machine.GetCurrentState().GetId());
    ParameterModel::UnsignedRangeValue track_volume =
        std::get<ParameterModel::UnsignedRangeValue>(
            Store::SystemParameterStore::GetInstance()
                .Get(track_volume_ids[i])
                .GetValueVariant());
    audio_event_snapshot.rtos_parameter_track_volumes[i] = track_volume.current;
  }

  xQueueOverwrite(context.audio_event_snapshot_mailbox, &audio_event_snapshot);
}
