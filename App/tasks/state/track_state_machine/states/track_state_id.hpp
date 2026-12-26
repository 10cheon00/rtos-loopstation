#ifndef TRACK_STATE_ID_HPP
#define TRACK_STATE_ID_HPP

#include <algorithm>
#include <array>
#include <cstdbool>
#include <cstdint>

#include "id.h"
#include "track_config.h"
#include "utils.hpp"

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

using TrackIdArray = std::array<TrackStateMachine::Id, TRACK_COUNT>;

inline constexpr Id ACTIVE_IDS[] = {
    Id::RECORDING, Id::RESERVED_STOPPING,    Id::RESERVED_PLAYING,
    Id::PLAYING,   Id::RESERVED_OVERDUBBING, Id::OVERDUBBING,
};

inline bool IsActive(Id id) {
  return std::find(std::begin(ACTIVE_IDS), std::end(ACTIVE_IDS), id) !=
         std::end(ACTIVE_IDS);
}
inline bool IsInactive(Id id) { return !IsActive(id); }

inline constexpr Id RESERVATION_IDS[] = {
    Id::RESERVED_RECORDING,
    Id::RESERVED_PLAYING,
    Id::RESERVED_STOPPING,
    Id::RESERVED_OVERDUBBING,
};

inline bool IsReservation(Id id) {
  return std::find(std::begin(RESERVATION_IDS), std::end(RESERVATION_IDS),
                   id) != std::end(RESERVATION_IDS);
}

using TrackIdArray = std::array<Id, TRACK_COUNT>;

}  // namespace TrackStateMachine

#endif
