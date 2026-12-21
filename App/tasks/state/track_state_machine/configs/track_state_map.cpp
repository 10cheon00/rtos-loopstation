#include "track_state_map.hpp"

#include "enum_map.hpp"
#include "track_state.hpp"

namespace TrackStatePointerMap {

using namespace TrackStateMachine;

static NoneState none_state;
static IdleState idle_state;
static ReservedRecordingState reserved_recording_state;
static RecordingState recording_state;
static ReservedStoppingState reserved_stopping_state;
static StoppedState stopped_state;
static ReservedPlayingState reserved_playing_state;
static PlayingState playing_state;
static OverdubbingState overdubbing_state;
static ReservedOverdubbingState reserved_overdubbing_state;

/**
 * 포인터로 관리하여야 자식 클래스 인스턴스를 가리킬 수 있음
 */
static constexpr EnumMap<Id, State*> track_state_pointer_map{
    {Id::NONE, &none_state},
    {Id::IDLE, &idle_state},
    {Id::RESERVED_RECORDING, &reserved_recording_state},
    {Id::RECORDING, &recording_state},
    {Id::RESERVED_STOPPING, &reserved_stopping_state},
    {Id::STOPPED, &stopped_state},
    {Id::RESERVED_PLAYING, &reserved_playing_state},
    {Id::PLAYING, &playing_state},
    {Id::OVERDUBBING, &overdubbing_state},
    {Id::RESERVED_OVERDUBBING, &reserved_overdubbing_state},
};

State& Get(Id id) { return *track_state_pointer_map[id]; }

}  // namespace TrackStatePointerMap
