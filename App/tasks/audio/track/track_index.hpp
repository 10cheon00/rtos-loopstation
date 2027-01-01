#ifndef TRACK_INDEX_HPP
#define TRACK_INDEX_HPP

#include <array>

#include "track_config.h"

enum class TrackIndex {
  ONE,
  TWO,
  THREE,
  FOUR,
  FIVE,
  COUNT,
};

constexpr const std::array<TrackIndex, TRACK_COUNT> TrackIndexArray = {
    TrackIndex::ONE,  TrackIndex::TWO,  TrackIndex::THREE,
    TrackIndex::FOUR, TrackIndex::FIVE,
};

#endif
