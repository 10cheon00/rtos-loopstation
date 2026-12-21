#ifndef TRACK_STATE_MAP_HPP
#define TRACK_STATE_MAP_HPP

#include "track_state.hpp"
#include "track_state_id.hpp"

namespace TrackStatePointerMap {

using namespace TrackStateMachine;

State& Get(Id id);

}  // namespace TrackStatePointerMap

#endif
