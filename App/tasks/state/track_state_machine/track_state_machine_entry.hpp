#ifndef TRACK_STATE_MACHINE_ENTRY_HPP
#define TRACK_STATE_MACHINE_ENTRY_HPP

#include "button_id.hpp"
#include "track_state_machine.hpp"

namespace TrackStateMachine {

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

using TrackEntryArray = std::array<TrackEntry, TRACK_COUNT>;

}  // namespace TrackStateMachine

#endif
