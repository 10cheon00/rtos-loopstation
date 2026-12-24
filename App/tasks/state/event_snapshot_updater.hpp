#ifndef EVENT_SNAPSHOT_UPDATER_HPP
#define EVENT_SNAPSHOT_UPDATER_HPP

#include "audio_messages.h"
#include "display_messages.h"
#include "track_state_id.hpp"
#include "track_state_machine_entry.hpp"

namespace EventSnapshotUpdater {

void UpdateDisplaySnapshot(RtosMessage_DisplaySnapshot& last_snapshot);

void UpdateAudioEventSnapshot(
    RtosMessage_AudioEventSnapshot& snapshot,
    TrackStateMachine::TrackIdArray& track_ids);

}  // namespace EventSnapshotUpdater

#endif
