#include "state_task_context.hpp"

namespace StateTask {

constexpr TrackStateMachine::TrackButtonIdSet track_button_id_sets[5] = {
    {ButtonId::TRACK_1_PLAY_RECORD, ButtonId::TRACK_1_STOP},
    {ButtonId::TRACK_2_PLAY_RECORD, ButtonId::TRACK_2_STOP},
    {ButtonId::TRACK_3_PLAY_RECORD, ButtonId::TRACK_3_STOP},
    {ButtonId::TRACK_4_PLAY_RECORD, ButtonId::TRACK_4_STOP},
    {ButtonId::TRACK_5_PLAY_RECORD, ButtonId::TRACK_5_STOP},
};

bool IsValidInitParams(const StateInitParams* params) {
  return (params != 0) && (params->state_event_queue != 0) &&
         (params->audio_event_snapshot_mailbox != 0) &&
         (params->display_snapshot_mailbox != 0) && (params->hi2c != NULL) &&
         (params->i2c_mutex != 0) && (params->system_init_event != 0) &&
         (params->loop_quantization_timer != 0);
}

void InitContext(Context& context, const StateInitParams* params) {
  context.event.state_event_queue = params->state_event_queue;
  context.event.display_snapshot_mailbox = params->display_snapshot_mailbox;
  context.event.audio_event_snapshot_mailbox = params->audio_event_snapshot_mailbox;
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
  for (uint8_t i = 0; i < TRACK_COUNT; i++) {
    context.track_entries[i].track_button_id_set = track_button_id_sets[i];
  }
}

}  // namespace StateTask