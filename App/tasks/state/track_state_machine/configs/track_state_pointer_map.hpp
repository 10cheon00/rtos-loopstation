#ifndef TRACK_STATE_POINTER_MAP_HPP
#define TRACK_STATE_POINTER_MAP_HPP

#include "track_state.hpp"

namespace TrackStatePointerMap {

using namespace TrackStateMachine;

using TrackStatePointer = State*;

TrackStatePointer Get(Id id);

}  // namespace TrackStatePointerMap

namespace TrackStatePointerMap {
namespace TrackStateClass {

using namespace TrackStateMachine;

class IdleState : public State {
 public:
  IdleState()
      : State(Id::IDLE,
              // 첫 녹음은 마스터 템포의 기준이 되므로 즉시 시작한다.
              {
                  {
                      ActionId::NONE,
                      {Id::IDLE, Id::IDLE},
                  },
                  {
                      ActionId::ENTER_RECORD_PLAY,
                      {Id::RECORDING, Id::RESERVED_RECORDING},
                  },
                  {ActionId::ENTER_STOP, {Id::IDLE, Id::IDLE}},
              }) {}

  void OnEnter(Context& context) override {}
};

class RecordingState : public State {
 public:
  RecordingState()
      : State(Id::RECORDING,
              {
                  {
                      ActionId::NONE,
                      {Id::RECORDING, Id::RECORDING},
                  },
                  {
                      ActionId::ENTER_RECORD_PLAY,
                      {Id::PLAYING, Id::RESERVED_PLAYING},
                  },
                  {ActionId::ENTER_STOP, {Id::STOPPED, Id::RESERVED_STOPPING}},
              }) {}

  void OnEnter(Context& context) override {}
};

class PlayingState : public State {
 public:
  PlayingState()
      : State(Id::PLAYING,
              {
                  {
                      ActionId::NONE,
                      {Id::PLAYING, Id::PLAYING},
                  },
                  {
                      ActionId::ENTER_RECORD_PLAY,
                      {Id::OVERDUBBING, Id::OVERDUBBING},
                  },
                  {ActionId::ENTER_STOP, {Id::STOPPED, Id::STOPPED}},
              }) {}

  void OnEnter(Context& context) override {}
};

class StoppedState : public State {
 public:
  StoppedState()
      : State(Id::STOPPED,
              {
                  {
                      ActionId::NONE,
                      {Id::STOPPED, Id::STOPPED},
                  },
                  {
                      ActionId::ENTER_RECORD_PLAY,
                      {Id::PLAYING, Id::PLAYING},
                  },
                  {ActionId::ENTER_STOP, {Id::STOPPED, Id::STOPPED}},
                  {ActionId::ENTER_RESET, {Id::IDLE, Id::IDLE}},
              }) {}

  void OnEnter(Context& context) override {}
};

class OverdubbingState : public State {
 public:
  OverdubbingState()
      : State(Id::OVERDUBBING,
              {
                  {
                      ActionId::NONE,
                      {Id::OVERDUBBING, Id::OVERDUBBING},
                  },
                  {
                      ActionId::ENTER_RECORD_PLAY,
                      {Id::PLAYING, Id::PLAYING},
                  },
                  {ActionId::ENTER_STOP, {Id::STOPPED, Id::STOPPED}},
              }) {}

  void OnEnter(Context& context) override {}
};

class ReservedRecordingState : public State {
 public:
  ReservedRecordingState()
      : State(Id::RESERVED_RECORDING,
              {
                  {
                      ActionId::NONE,
                      {Id::RESERVED_RECORDING, Id::RESERVED_RECORDING},
                  },
                  {
                      ActionId::ENTER_RECORD_PLAY,
                      {Id::RECORDING, Id::RESERVED_RECORDING},
                  },
                  {
                      ActionId::ENTER_STOP,
                      {Id::RESERVED_RECORDING, Id::RESERVED_RECORDING},
                  },
              }) {}
};

class ReservedStoppingState : public State {
 public:
  ReservedStoppingState()
      : State(Id::RESERVED_STOPPING,
              {
                  {
                      ActionId::NONE,
                      {Id::RESERVED_STOPPING, Id::RESERVED_STOPPING},
                  },
                  {
                      ActionId::ENTER_RECORD_PLAY,
                      {Id::STOPPED, Id::RESERVED_PLAYING},
                  },
                  {ActionId::ENTER_STOP, {Id::STOPPED, Id::RESERVED_STOPPING}},
              }) {}
};

class ReservedPlayingState : public State {
 public:
  ReservedPlayingState()
      : State(Id::RESERVED_PLAYING,
              {
                  {
                      ActionId::NONE,
                      {Id::RESERVED_PLAYING, Id::RESERVED_PLAYING},
                  },
                  {
                      ActionId::ENTER_RECORD_PLAY,
                      {Id::PLAYING, Id::RESERVED_PLAYING},
                  },
                  {ActionId::ENTER_STOP, {Id::PLAYING, Id::RESERVED_STOPPING}},
              }) {}
};

}  // namespace TrackStateClass
}  // namespace TrackStatePointerMap

#endif
