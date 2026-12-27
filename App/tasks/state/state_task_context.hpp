#ifndef STATE_TASK_CONTEXT_HPP
#define STATE_TASK_CONTEXT_HPP

#include <array>

#include "FreeRTOS.h"
#include "display_messages.h"
#include "parameter_updater.hpp"
#include "queue.h"
#include "state_initparams.h"
#include "track_config.h"
#include "track_state_machine_entry.hpp"
#include "track_index.hpp"
#include "track_state_machine.hpp"
#include "ui_state_machine.hpp"

namespace StateTask {

struct Event {
  osMessageQueueId_t state_event_queue;
  QueueHandle_t display_snapshot_mailbox;
  QueueHandle_t audio_event_snapshot_mailbox;
  RtosMessage_DisplaySnapshot last_display_snapshot{};
};

struct Bpm {
  TickType_t start_recording_ticks;
  float bpm;
};

// TODO:
// LoopQuantization 대신 LoopSync 단어 사용하기
struct LoopQuantization {
  osTimerId_t timer;
};

struct System {
  TickType_t beats_start_ticks;  // BPM이 계산되고 나서 아무 트랙이든지 재생을
                                 // 시작하거나 녹음을 시작한 시간의 틱
};

struct Context {
  Event event;
  UiStateMachine::Context ui_state_machine_context;
  UiStateMachine::StateMachine ui_state_machine{ui_state_machine_context};

  TrackStateMachine::TrackEntryArray track_entries;
  TrackIndex selected_track_index; // 마지막으로 수정한 트랙 인덱스
  ParameterUpdater::FxSelection fx_selection;
  Bpm master_bpm;
  LoopQuantization loop_quantization;
  System system;
};

bool IsValidInitParams(const StateInitParams* params);
void InitContext(Context& context, const StateInitParams* params);

}  // namespace StateTask

#endif
