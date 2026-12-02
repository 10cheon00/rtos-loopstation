#ifndef TRACK_STATE_ID_HPP
#define TRACK_STATE_ID_HPP

#include <cstdint>

#include "id.h"

namespace TrackStateMachine {

enum class Id : std::uint8_t {
  NONE = ID_NONE,
  IDLE,
  RESERVED_RECORDING,
  RECORDING,
  RESERVED_STOPPING,
  STOPPED,
  RESERVED_PLAYING,
  PLAYING,
  RESERVED_OVERDUBBING,
  OVERDUBBING,
  COUNT,
};

}

#endif
