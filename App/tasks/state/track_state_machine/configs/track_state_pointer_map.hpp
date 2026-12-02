#ifndef TRACK_STATE_POINTER_MAP_HPP
#define TRACK_STATE_POINTER_MAP_HPP

#include "track_state.hpp"
#include "track_state_id.hpp"
#include "track_state_action_id.hpp"
#include "track_state_transition_condition.hpp"

namespace TrackStatePointerMap {

using namespace TrackStateMachine;

// TODO:
// UI 상태 머신과 용어 일치시키기
using TrackStatePointer = State*;

TrackStatePointer Get(Id id);

}  // namespace TrackStatePointerMap

namespace TrackStatePointerMap {
namespace TrackStateClass {

using namespace TrackStateMachine;

class IdleState : public State {
 public:
  explicit IdleState() : State(Id::IDLE) {
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::ALL_IDLE_TRACK] = Id::RECORDING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::ALL_IDLE_OR_STOPPED_TRACK] =
                      Id::RECORDING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_PLAYING] = Id::RECORDING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_FIRST_RECORDING] =
                      Id::RESERVED_RECORDING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_RECORDING] = Id::RECORDING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_OVERDUBBING] =
                      Id::RESERVED_RECORDING;

    transition_map[ActionId::ENTER_STOP][TransitionCondition::ALL_IDLE_TRACK] =
        Id::IDLE;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::ALL_IDLE_OR_STOPPED_TRACK] = Id::IDLE;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_PLAYING] = Id::IDLE;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_FIRST_RECORDING] = Id::IDLE;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_RECORDING] = Id::IDLE;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_OVERDUBBING] = Id::IDLE;
  }

  void OnEnter(Context& context) override {}
};

class RecordingState : public State {
 public:
  RecordingState() : State(Id::RECORDING) {
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::ALL_IDLE_TRACK] = Id::PLAYING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::ALL_IDLE_OR_STOPPED_TRACK] =
                      Id::RESERVED_PLAYING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_PLAYING] =
                      Id::RESERVED_PLAYING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_FIRST_RECORDING] =
                      Id::RECORDING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_RECORDING] = Id::RECORDING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_OVERDUBBING] =
                      Id::RECORDING;

    transition_map[ActionId::ENTER_STOP][TransitionCondition::ALL_IDLE_TRACK] =
        Id::RESERVED_STOPPING;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::ALL_IDLE_OR_STOPPED_TRACK] =
                      Id::RESERVED_STOPPING;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_PLAYING] = Id::RECORDING;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_FIRST_RECORDING] =
                      Id::RECORDING;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_RECORDING] = Id::RECORDING;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_OVERDUBBING] =
                      Id::RECORDING;
  }

  void OnEnter(Context& context) override {}
};

class PlayingState : public State {
 public:
  PlayingState() : State(Id::PLAYING) {
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::ALL_IDLE_TRACK] = Id::OVERDUBBING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::ALL_IDLE_OR_STOPPED_TRACK] =
                      Id::OVERDUBBING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_PLAYING] = Id::OVERDUBBING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_FIRST_RECORDING] =
                      Id::RESERVED_OVERDUBBING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_RECORDING] =
                      Id::RESERVED_OVERDUBBING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_OVERDUBBING] =
                      Id::OVERDUBBING;

    transition_map[ActionId::ENTER_STOP][TransitionCondition::ALL_IDLE_TRACK] =
        Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::ALL_IDLE_OR_STOPPED_TRACK] =
                      Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_PLAYING] = Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_FIRST_RECORDING] =
                      Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_RECORDING] = Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_OVERDUBBING] = Id::STOPPED;
  }

  void OnEnter(Context& context) override {}
};

class StoppedState : public State {
 public:
  StoppedState() : State(Id::STOPPED) {
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::ALL_IDLE_TRACK] = Id::PLAYING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::ALL_IDLE_OR_STOPPED_TRACK] =
                      Id::PLAYING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_PLAYING] = Id::PLAYING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_FIRST_RECORDING] =
                      Id::PLAYING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_RECORDING] = Id::PLAYING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_OVERDUBBING] = Id::PLAYING;

    transition_map[ActionId::ENTER_STOP][TransitionCondition::ALL_IDLE_TRACK] =
        Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::ALL_IDLE_OR_STOPPED_TRACK] =
                      Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_PLAYING] = Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_FIRST_RECORDING] =
                      Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_RECORDING] = Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_OVERDUBBING] = Id::STOPPED;

    transition_map[ActionId::ENTER_RESET][TransitionCondition::ALL_IDLE_TRACK] =
        Id::IDLE;
    transition_map[ActionId::ENTER_RESET]
                  [TransitionCondition::ALL_IDLE_OR_STOPPED_TRACK] = Id::IDLE;
    transition_map[ActionId::ENTER_RESET]
                  [TransitionCondition::OTHER_TRACK_PLAYING] = Id::IDLE;
    transition_map[ActionId::ENTER_RESET]
                  [TransitionCondition::OTHER_TRACK_FIRST_RECORDING] = Id::IDLE;
    transition_map[ActionId::ENTER_RESET]
                  [TransitionCondition::OTHER_TRACK_RECORDING] = Id::IDLE;
    transition_map[ActionId::ENTER_RESET]
                  [TransitionCondition::OTHER_TRACK_OVERDUBBING] = Id::IDLE;
  }

  void OnEnter(Context& context) override {}
};

class OverdubbingState : public State {
 public:
  OverdubbingState() : State(Id::OVERDUBBING) {
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::ALL_IDLE_TRACK] = Id::PLAYING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::ALL_IDLE_OR_STOPPED_TRACK] =
                      Id::PLAYING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_PLAYING] = Id::PLAYING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_FIRST_RECORDING] =
                      Id::PLAYING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_RECORDING] = Id::PLAYING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_OVERDUBBING] = Id::PLAYING;

    transition_map[ActionId::ENTER_STOP][TransitionCondition::ALL_IDLE_TRACK] =
        Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::ALL_IDLE_OR_STOPPED_TRACK] =
                      Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_PLAYING] = Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_FIRST_RECORDING] =
                      Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_RECORDING] = Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_OVERDUBBING] = Id::STOPPED;
  }

  void OnEnter(Context& context) override {}
};

/**
 * IDLE -> RECORDING 상태 전이를 예약함을 나타내는 중간 상태
 */
class ReservedRecordingState : public State {
 public:
  ReservedRecordingState() : State(Id::RESERVED_RECORDING) {
    // transition_map[ActionId::ENTER_RECORD_PLAY]
    //               [TransitionCondition::ALL_IDLE_TRACK] = Id::PLAYING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::ALL_IDLE_OR_STOPPED_TRACK] =
                      Id::PLAYING;
    transition_map[ActionId::ENTER_RECORD_PLAY]
                  [TransitionCondition::OTHER_TRACK_PLAYING] = Id::PLAYING;
    // transition_map[ActionId::ENTER_RECORD_PLAY]
    //               [TransitionCondition::OTHER_TRACK_FIRST_RECORDING] =
    //                   Id::PLAYING;
    // transition_map[ActionId::ENTER_RECORD_PLAY]
    //               [TransitionCondition::OTHER_TRACK_RECORDING] = Id::PLAYING;
    // transition_map[ActionId::ENTER_RECORD_PLAY]
    //               [TransitionCondition::OTHER_TRACK_OVERDUBBING] = Id::PLAYING;

    transition_map[ActionId::ENTER_STOP][TransitionCondition::ALL_IDLE_TRACK] =
        Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::ALL_IDLE_OR_STOPPED_TRACK] =
                      Id::STOPPED;
    transition_map[ActionId::ENTER_STOP]
                  [TransitionCondition::OTHER_TRACK_PLAYING] = Id::STOPPED;
    // transition_map[ActionId::ENTER_STOP]
    //               [TransitionCondition::OTHER_TRACK_FIRST_RECORDING] =
    //                   Id::STOPPED;
    // transition_map[ActionId::ENTER_STOP]
    //               [TransitionCondition::OTHER_TRACK_RECORDING] = Id::STOPPED;
    // transition_map[ActionId::ENTER_STOP]
    //               [TransitionCondition::OTHER_TRACK_OVERDUBBING] = Id::STOPPED;
  }
  void OnEnter(Context& context) override {}
};

class ReservedStoppingState : public State {
 public:
  ReservedStoppingState()
      : State(Id::RESERVED_STOPPING,
              {
                  {
                      ActionId::NONE,
                      {{TransitionCondition::NONE, Id::RESERVED_STOPPING}},
                  },
                  {
                      ActionId::ENTER_RECORD_PLAY,
                      // 기존 예약 도착: Id::NONE
                      {{TransitionCondition::NONE, Id::RESERVED_PLAYING}},
                  },
                  // 기존 예약 도착: Id::NONE
                  {ActionId::ENTER_STOP,
                   {{TransitionCondition::NONE, Id::STOPPED}}},
              }) {}
  void OnEnter(Context& context) override {}
};

class ReservedPlayingState : public State {
 public:
  ReservedPlayingState()
      : State(Id::RESERVED_PLAYING,
              {
                  {
                      ActionId::NONE,
                      {{TransitionCondition::NONE, Id::RESERVED_PLAYING}},
                  },
                  {
                      ActionId::ENTER_RECORD_PLAY,
                      // 기존 예약 도착: Id::NONE
                      {{TransitionCondition::NONE, Id::PLAYING}},
                  },
                  // 기존 예약 도착: Id::NONE
                  {ActionId::ENTER_STOP,
                   {{TransitionCondition::NONE, Id::RESERVED_STOPPING}}},
              }) {}
  void OnEnter(Context& context) override {}
};

class ReservedOverdubbingState : public State {
 public:
  ReservedOverdubbingState()
      : State(Id::RESERVED_OVERDUBBING,
              {
                  {
                      ActionId::NONE,
                      {{TransitionCondition::NONE, Id::RESERVED_OVERDUBBING}},
                  },
                  {
                      ActionId::ENTER_RECORD_PLAY,
                      // 기존 예약 도착: Id::NONE
                      {{TransitionCondition::NONE, Id::OVERDUBBING}},
                  },
                  // 기존 예약 도착: Id::NONE
                  {ActionId::ENTER_STOP,
                   {{TransitionCondition::NONE, Id::STOPPED}}},
              }) {}

  void OnEnter(Context& context) override {}
};

}  // namespace TrackStateClass
}  // namespace TrackStatePointerMap

#endif
