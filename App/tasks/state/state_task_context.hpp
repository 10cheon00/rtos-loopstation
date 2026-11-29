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
  TickType_t end_recording_ticks;
  TickType_t last_beat_ticks;
  float bpm;
};

struct LoopQuantizationContext {
  std::uint8_t track_index;
  TrackStateMachine::ActionId action_id;
  osTimerId_t timer;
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
  std::optional<TrackEntry> on_recording_track;
};

#endif
