#ifndef TRACK_STATE_MACHINE_CONTEXT_HPP
#define TRACK_STATE_MACHINE_CONTEXT_HPP

#include "cmsis_os2.h"
#include "track_state_action_id.hpp"
#include "track_state_transition_condition.hpp"

namespace TrackStateMachine {

struct TransitionReservation {
  ActionId action_id;
  TransitionCondition transition_condition;
};

struct Context {
  TransitionReservation transition_reservation;
};

}  // namespace TrackStateMachine

#endif