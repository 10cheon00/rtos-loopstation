#ifndef TRACK_STATE_POINTER_MAP_HPP
#define TRACK_STATE_POINTER_MAP_HPP

#include "track_state.hpp"
#include "track_state_action_id.hpp"
#include "track_state_id.hpp"
#include "track_state_transition_condition.hpp"

namespace TrackStatePointerMap {

using namespace TrackStateMachine;

// TODO:
// UI 상태 머신과 용어 일치시키기
using TrackStatePointer = State*;

TrackStatePointer Get(Id id);

namespace TrackStateClass {

using namespace TrackStateMachine;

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

}  // namespace TrackStateClass
}  // namespace TrackStatePointerMap

#endif
