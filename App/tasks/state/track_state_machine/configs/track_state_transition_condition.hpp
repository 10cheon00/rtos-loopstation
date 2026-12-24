#ifndef TRACK_STATE_TRANSITION_CONTIDITION_HPP
#define TRACK_STATE_TRANSITION_CONTIDITION_HPP

namespace TrackStateMachine {

enum class TransitionCondition {
  NONE = 0,
  ALL_OTHER_TRACK_IDLE_TRACK, // 모든 트랙이 IDLE
  ALL_OTHER_TRACK_IDLE_OR_STOPPED_TRACK, // 모든 트랙이 is IDLE or STOPPED
  OTHER_TRACK_PLAYING, // 녹음 중인 트랙이 없음
  OTHER_TRACK_FIRST_RECORDING, // 트랙이 이 시스템 최초로 녹음중
  OTHER_TRACK_RECORDING, // 트랙이 녹음중(녹음 예약 상태 포함)
  OTHER_TRACK_OVERDUBBING, // 트랙이 오버더빙중
  COUNT,
};

}  // namespace TrackStateMachine

#endif
