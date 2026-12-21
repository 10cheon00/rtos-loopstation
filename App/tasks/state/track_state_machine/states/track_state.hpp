#ifndef TRACK_STATE_HPP
#define TRACK_STATE_HPP

#include <initializer_list>

#include "enum_map.hpp"
#include "track_state_action_id.hpp"
#include "track_state_id.hpp"
#include "track_state_machine_context.hpp"
#include "track_state_transition_condition.hpp"

namespace TrackStateMachine {

using TransitionConditionMap = EnumMap<TransitionCondition, Id>;
using TransitionEntry = EnumEntry<ActionId, TransitionConditionMap>;
using TransitionMap = EnumMap<ActionId, TransitionConditionMap>;

class State {
 protected:
  explicit State(Id id, const TransitionMap& transition_map)
      : id(id), transition_map(transition_map) {}

  explicit State(Id id,
                 std::initializer_list<TransitionEntry> transition_entries)
      : State(id, TransitionMap{transition_entries}) {}

 public:
  const Id GetNextStateIdFrom(ActionId action_id,
                              TransitionCondition transition_condition) const {
    return transition_map[action_id][transition_condition];
  }

  virtual void OnEnter(Context& context) {}
  const Id GetId() { return id; }

 private:
  const Id id;
  const TransitionMap transition_map;
};

class NoneState : public State {
 public:
  explicit NoneState();

  void OnEnter(Context& context) override {}
};

class IdleState : public State {
 public:
  explicit IdleState();

  void OnEnter(Context& context) override {}
};

class RecordingState : public State {
 public:
  RecordingState();

  void OnEnter(Context& context) override {}
};

class PlayingState : public State {
 public:
  PlayingState();

  void OnEnter(Context& context) override {}
};

class StoppedState : public State {
 public:
  StoppedState();

  void OnEnter(Context& context) override {}
};

class OverdubbingState : public State {
 public:
  OverdubbingState();

  void OnEnter(Context& context) override {}
};

/**
 * IDLE -> RECORDING 상태 전이를 예약함을 나타내는 중간 상태
 */
class ReservedRecordingState : public State {
 public:
  ReservedRecordingState();

  void OnEnter(Context& context) override {}
};

class ReservedStoppingState : public State {
 public:
  ReservedStoppingState();

  void OnEnter(Context& context) override {}
};

class ReservedPlayingState : public State {
 public:
  ReservedPlayingState();

  void OnEnter(Context& context) override {}
};

class ReservedOverdubbingState : public State {
 public:
  ReservedOverdubbingState();

  void OnEnter(Context& context) override {}
};

}  // namespace TrackStateMachine

#endif
