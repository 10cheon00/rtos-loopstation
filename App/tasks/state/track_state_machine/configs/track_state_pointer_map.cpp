#include "track_state_pointer_map.hpp"

#include "enum_map.hpp"

namespace TrackStatePointerMap {
namespace TrackStateClass {

using namespace TrackStateMachine;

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
