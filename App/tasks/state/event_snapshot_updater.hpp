#ifndef EVENT_SNAPSHOT_UPDATER_HPP
#define EVENT_SNAPSHOT_UPDATER_HPP

#include "audio_messages.h"
#include "display_messages.h"
#include "parameter_updater.hpp"
#include "track_index.hpp"
#include "track_state_id.hpp"
#include "ui_state_machine.hpp"

namespace EventSnapshotUpdater {

struct DisplaySnapshotParams {
  UiStateMachine::State& ui_state;
  ParameterUpdater::FxSelection& fx_selection;
  TrackStateMachine::TrackIdArray& track_ids;
  TrackIndex selected_track_index;
};

void UpdateDisplaySnapshot(RtosMessage_DisplaySnapshot& last_snapshot,
                           const DisplaySnapshotParams params);

void UpdateAudioEventSnapshot(RtosMessage_AudioEventSnapshot& snapshot,
                              TrackStateMachine::TrackIdArray& track_ids);

}  // namespace EventSnapshotUpdater

#endif
