#ifndef UI_STATE_SLOT_INDEX_HPP
#define UI_STATE_SLOT_INDEX_HPP

#include <array>

#include "enum_id.hpp"

enum class SlotIndex : EnumId {
  A = 0,
  B,
  C,
  D,
  COUNT,
  INVALID = COUNT,
};

constexpr const std::array<SlotIndex, 4> SlotIndexArray = {
    SlotIndex::A, SlotIndex::B, SlotIndex::C, SlotIndex::D};

#endif
