#ifndef STATE_TASK_CONTEXT_HPP
#define STATE_TASK_CONTEXT_HPP

#include <array>

#include "FreeRTOS.h"
#include "button_id.hpp"
#include "parameter_updater.hpp"
#include "queue.h"
#include "track_config.h"
#include "track_state_machine.hpp"
#include "ui_state_machine.hpp"

struct TrackButtonIdSet {
  ButtonId play_record_id;
  ButtonId stop_id;
};

struct TrackEntry {
  TrackStateMachine::Context context;
  TrackStateMachine::StateMachine state_machine{context,
                                                TrackStateMachine::Id::IDLE};
  TrackButtonIdSet track_button_id_set;
};

struct BpmContext {
  TickType_t start_recording_ticks;
  float bpm;
};

struct LoopQuantizationContext {
  osTimerId_t timer;
};

struct SystemContext {
  TickType_t beats_start_ticks;  // BPM이 계산되고 나서 아무 트랙이든지 재생을
                                 // 시작하거나 녹음을 시작한 시간의 틱
};

struct StateTaskContext {
  osMessageQueueId_t state_event_queue;
  QueueHandle_t display_snapshot_mailbox;
  QueueHandle_t audio_event_snapshot_mailbox;
  RtosMessage_DisplaySnapshot last_display_snapshot{};

  UiStateMachine::Context ui_state_machine_context;
  UiStateMachine::StateMachine ui_state_machine{ui_state_machine_context,
                                                UiStateMachine::Id::HOME};

  std::array<TrackEntry, TRACK_COUNT> track_entry;
  ParameterUpdater::FxSelection fx_selection;
  BpmContext master_bpm;
  LoopQuantizationContext loop_quantization;
  SystemContext system;
};

#endif
