#include "track_state_pointer_map.hpp"

#include "enum_map.hpp"

namespace TrackStatePointerMap {
namespace TrackStateClass {

using namespace TrackStateMachine;

// 입력 행동별로 {조건, 도착 상태}를 나열한다. 미등록 조합은 Id::NONE이다.
// 짧은 별칭으로 자동 정렬 후에도 각 전이를 한 줄에 표시한다.
namespace {
using Condition = TransitionCondition;

constexpr TransitionMap idle_transition_map{
    {ActionId::ENTER_RECORD_PLAY,
     {
         {Condition::ALL_IDLE_TRACK, Id::RECORDING},
         {Condition::ALL_IDLE_OR_STOPPED_TRACK, Id::RECORDING},
         {Condition::OTHER_TRACK_PLAYING, Id::RECORDING},
         {Condition::OTHER_TRACK_FIRST_RECORDING, Id::RESERVED_RECORDING},
         {Condition::OTHER_TRACK_RECORDING, Id::RECORDING},
         {Condition::OTHER_TRACK_OVERDUBBING, Id::RESERVED_RECORDING},
     }},
    {ActionId::ENTER_STOP,
     {
         {Condition::ALL_IDLE_TRACK, Id::IDLE},
         {Condition::ALL_IDLE_OR_STOPPED_TRACK, Id::IDLE},
         {Condition::OTHER_TRACK_PLAYING, Id::IDLE},
         {Condition::OTHER_TRACK_FIRST_RECORDING, Id::IDLE},
         {Condition::OTHER_TRACK_RECORDING, Id::IDLE},
         {Condition::OTHER_TRACK_OVERDUBBING, Id::IDLE},
     }},
};

constexpr TransitionMap recording_transition_map{
    {ActionId::ENTER_RECORD_PLAY,
     {
         {Condition::ALL_IDLE_TRACK, Id::PLAYING},
         {Condition::ALL_IDLE_OR_STOPPED_TRACK, Id::RESERVED_PLAYING},
         {Condition::OTHER_TRACK_PLAYING, Id::RESERVED_PLAYING},
         {Condition::OTHER_TRACK_FIRST_RECORDING, Id::RECORDING},
         {Condition::OTHER_TRACK_RECORDING, Id::RECORDING},
         {Condition::OTHER_TRACK_OVERDUBBING, Id::RECORDING},
     }},
    {ActionId::ENTER_STOP,
     {
         {Condition::ALL_IDLE_TRACK, Id::RESERVED_STOPPING},
         {Condition::ALL_IDLE_OR_STOPPED_TRACK, Id::RESERVED_STOPPING},
         {Condition::OTHER_TRACK_PLAYING, Id::RECORDING},
         {Condition::OTHER_TRACK_FIRST_RECORDING, Id::RECORDING},
         {Condition::OTHER_TRACK_RECORDING, Id::RECORDING},
         {Condition::OTHER_TRACK_OVERDUBBING, Id::RECORDING},
     }},
};

constexpr TransitionMap playing_transition_map{
    {ActionId::ENTER_RECORD_PLAY,
     {
         {Condition::ALL_IDLE_TRACK, Id::OVERDUBBING},
         {Condition::ALL_IDLE_OR_STOPPED_TRACK, Id::OVERDUBBING},
         {Condition::OTHER_TRACK_PLAYING, Id::OVERDUBBING},
         {Condition::OTHER_TRACK_FIRST_RECORDING, Id::RESERVED_OVERDUBBING},
         {Condition::OTHER_TRACK_RECORDING, Id::RESERVED_OVERDUBBING},
         {Condition::OTHER_TRACK_OVERDUBBING, Id::OVERDUBBING},
     }},
    {ActionId::ENTER_STOP,
     {
         {Condition::ALL_IDLE_TRACK, Id::STOPPED},
         {Condition::ALL_IDLE_OR_STOPPED_TRACK, Id::STOPPED},
         {Condition::OTHER_TRACK_PLAYING, Id::STOPPED},
         {Condition::OTHER_TRACK_FIRST_RECORDING, Id::STOPPED},
         {Condition::OTHER_TRACK_RECORDING, Id::STOPPED},
         {Condition::OTHER_TRACK_OVERDUBBING, Id::STOPPED},
     }},
};

constexpr TransitionMap stopped_transition_map{
    {ActionId::ENTER_RECORD_PLAY,
     {
         {Condition::ALL_IDLE_TRACK, Id::PLAYING},
         {Condition::ALL_IDLE_OR_STOPPED_TRACK, Id::PLAYING},
         {Condition::OTHER_TRACK_PLAYING, Id::PLAYING},
         {Condition::OTHER_TRACK_FIRST_RECORDING, Id::PLAYING},
         {Condition::OTHER_TRACK_RECORDING, Id::PLAYING},
         {Condition::OTHER_TRACK_OVERDUBBING, Id::PLAYING},
     }},
    {ActionId::ENTER_STOP,
     {
         {Condition::ALL_IDLE_TRACK, Id::STOPPED},
         {Condition::ALL_IDLE_OR_STOPPED_TRACK, Id::STOPPED},
         {Condition::OTHER_TRACK_PLAYING, Id::STOPPED},
         {Condition::OTHER_TRACK_FIRST_RECORDING, Id::STOPPED},
         {Condition::OTHER_TRACK_RECORDING, Id::STOPPED},
         {Condition::OTHER_TRACK_OVERDUBBING, Id::STOPPED},
     }},
    {ActionId::ENTER_RESET,
     {
         {Condition::ALL_IDLE_TRACK, Id::IDLE},
         {Condition::ALL_IDLE_OR_STOPPED_TRACK, Id::IDLE},
         {Condition::OTHER_TRACK_PLAYING, Id::IDLE},
         {Condition::OTHER_TRACK_FIRST_RECORDING, Id::IDLE},
         {Condition::OTHER_TRACK_RECORDING, Id::IDLE},
         {Condition::OTHER_TRACK_OVERDUBBING, Id::IDLE},
     }},
};

constexpr TransitionMap overdubbing_transition_map{
    {ActionId::ENTER_RECORD_PLAY,
     {
         {Condition::ALL_IDLE_TRACK, Id::PLAYING},
         {Condition::ALL_IDLE_OR_STOPPED_TRACK, Id::PLAYING},
         {Condition::OTHER_TRACK_PLAYING, Id::PLAYING},
         {Condition::OTHER_TRACK_FIRST_RECORDING, Id::PLAYING},
         {Condition::OTHER_TRACK_RECORDING, Id::PLAYING},
         {Condition::OTHER_TRACK_OVERDUBBING, Id::PLAYING},
     }},
    {ActionId::ENTER_STOP,
     {
         {Condition::ALL_IDLE_TRACK, Id::STOPPED},
         {Condition::ALL_IDLE_OR_STOPPED_TRACK, Id::STOPPED},
         {Condition::OTHER_TRACK_PLAYING, Id::STOPPED},
         {Condition::OTHER_TRACK_FIRST_RECORDING, Id::STOPPED},
         {Condition::OTHER_TRACK_RECORDING, Id::STOPPED},
         {Condition::OTHER_TRACK_OVERDUBBING, Id::STOPPED},
     }},
};

constexpr TransitionMap reserved_recording_transition_map{
    {ActionId::ENTER_RECORD_PLAY,
     {
         {Condition::ALL_IDLE_OR_STOPPED_TRACK, Id::PLAYING},
         {Condition::OTHER_TRACK_PLAYING, Id::PLAYING},
         // TODO: 미작성 조건의 전이 규칙을 확정한 뒤 추가한다.
         // {Condition::ALL_IDLE_TRACK, Id::PLAYING},
         // {Condition::OTHER_TRACK_FIRST_RECORDING, Id::PLAYING},
         // {Condition::OTHER_TRACK_RECORDING, Id::PLAYING},
         // {Condition::OTHER_TRACK_OVERDUBBING, Id::PLAYING},
     }},
    {ActionId::ENTER_STOP,
     {
         {Condition::ALL_IDLE_TRACK, Id::STOPPED},
         {Condition::ALL_IDLE_OR_STOPPED_TRACK, Id::STOPPED},
         {Condition::OTHER_TRACK_PLAYING, Id::STOPPED},
         // TODO: 미작성 조건의 전이 규칙을 확정한 뒤 추가한다.
         // {Condition::OTHER_TRACK_FIRST_RECORDING, Id::STOPPED},
         // {Condition::OTHER_TRACK_RECORDING, Id::STOPPED},
         // {Condition::OTHER_TRACK_OVERDUBBING, Id::STOPPED},
     }},
};

constexpr TransitionMap reserved_stopping_transition_map{
    {ActionId::NONE,
     {
         {Condition::NONE, Id::RESERVED_STOPPING},
     }},
    {ActionId::ENTER_RECORD_PLAY,
     {
         {Condition::NONE, Id::RESERVED_PLAYING},
         // 기존 예약 도착: Id::NONE
     }},
    {ActionId::ENTER_STOP,
     {
         {Condition::NONE, Id::STOPPED},
         // 기존 예약 도착: Id::NONE
     }},
};

constexpr TransitionMap reserved_playing_transition_map{
    {ActionId::NONE,
     {
         {Condition::NONE, Id::RESERVED_PLAYING},
     }},
    {ActionId::ENTER_RECORD_PLAY,
     {
         {Condition::NONE, Id::PLAYING},
         // 기존 예약 도착: Id::NONE
     }},
    {ActionId::ENTER_STOP,
     {
         {Condition::NONE, Id::RESERVED_STOPPING},
         // 기존 예약 도착: Id::NONE
     }},
};

constexpr TransitionMap reserved_overdubbing_transition_map{
    {ActionId::NONE,
     {
         {Condition::NONE, Id::RESERVED_OVERDUBBING},
     }},
    {ActionId::ENTER_RECORD_PLAY,
     {
         {Condition::NONE, Id::OVERDUBBING},
         // 기존 예약 도착: Id::NONE
     }},
    {ActionId::ENTER_STOP,
     {
         {Condition::NONE, Id::STOPPED},
         // 기존 예약 도착: Id::NONE
     }},
};

}  // namespace

IdleState::IdleState() : State(Id::IDLE, idle_transition_map) {}

RecordingState::RecordingState()
    : State(Id::RECORDING, recording_transition_map) {}

PlayingState::PlayingState() : State(Id::PLAYING, playing_transition_map) {}

StoppedState::StoppedState() : State(Id::STOPPED, stopped_transition_map) {}

OverdubbingState::OverdubbingState()
    : State(Id::OVERDUBBING, overdubbing_transition_map) {}

ReservedRecordingState::ReservedRecordingState()
    : State(Id::RESERVED_RECORDING, reserved_recording_transition_map) {}

ReservedStoppingState::ReservedStoppingState()
    : State(Id::RESERVED_STOPPING, reserved_stopping_transition_map) {}

ReservedPlayingState::ReservedPlayingState()
    : State(Id::RESERVED_PLAYING, reserved_playing_transition_map) {}

ReservedOverdubbingState::ReservedOverdubbingState()
    : State(Id::RESERVED_OVERDUBBING, reserved_overdubbing_transition_map) {}

// 미등록 조합은 EnumMap의 기본값인 Id::NONE으로 전이하지 않는다.
static IdleState idle_state;
static ReservedRecordingState reserved_recording_state;
static RecordingState recording_state;
static ReservedStoppingState reserved_stopping_state;
static StoppedState stopped_state;
static ReservedPlayingState reserved_playing_state;
static PlayingState playing_state;
static OverdubbingState overdubbing_state;
static ReservedOverdubbingState reseved_overdubbing_state;

}  // namespace TrackStateClass
}  // namespace TrackStatePointerMap

namespace TrackStatePointerMap {

using namespace TrackStateClass;

static constexpr EnumMap<Id, TrackStatePointer> track_state_map{
    {Id::NONE, nullptr},
    {Id::IDLE, &idle_state},
    {Id::RESERVED_RECORDING, &reserved_recording_state},
    {Id::RECORDING, &recording_state},
    {Id::RESERVED_STOPPING, &reserved_stopping_state},
    {Id::STOPPED, &stopped_state},
    {Id::RESERVED_PLAYING, &reserved_playing_state},
    {Id::PLAYING, &playing_state},
    {Id::OVERDUBBING, &overdubbing_state},
    {Id::RESERVED_OVERDUBBING, &reseved_overdubbing_state},
};

TrackStatePointer Get(Id id) { return track_state_map[id]; }

}  // namespace TrackStatePointerMap
