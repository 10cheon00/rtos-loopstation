#ifndef TRACK_STATE_ACTION_ID_HPP
#define TRACK_STATE_ACTION_ID_HPP

#include <cstdint>

namespace TrackStateMachine {

enum class ActionId : std::uint8_t {
  NONE = 0,
  ENTER_RECORD_PLAY,
  ENTER_STOP,
  ENTER_RESET,
  COUNT,
};

}  // namespace TrackStateMachine

#endif
