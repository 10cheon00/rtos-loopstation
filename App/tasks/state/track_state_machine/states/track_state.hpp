#ifndef TRACK_STATE_HPP
#define TRACK_STATE_HPP

#include <cstdint>
#include <initializer_list>

#include "enum_map.hpp"
#include "id.h"
#include "track_state_id.hpp"
#include "track_state_action_id.hpp"
#include "track_state_machine_context.hpp"
#include "track_state_transition_condition.hpp"

namespace TrackStateMachine {

using TransitionConditionMap = EnumMap<TransitionCondition, Id>;
using TransitionEntry = EnumEntry<ActionId, TransitionConditionMap>;
using TransitionMap = EnumMap<ActionId, TransitionConditionMap>;

class State {
 protected:
  explicit State(Id id)
      : id(id) {}

  explicit State(Id id, const TransitionMap& transition_map)
      : id(id), transition_map(transition_map) {}

  explicit State(Id id,
                 std::initializer_list<TransitionEntry> transition_entries)
      : State(id, TransitionMap{transition_entries}) {}

 public:
  const Id GetNextStateIdFrom(
      ActionId action_id, TransitionCondition transition_condition) const {
    return transition_map[action_id][transition_condition];
  }

  virtual void OnEnter(Context& context) {}
  const Id GetId() { return id; }

 protected:
  TransitionMap transition_map;
 private:
  const Id id;
};

}  // namespace TrackStateMachine

#endif
