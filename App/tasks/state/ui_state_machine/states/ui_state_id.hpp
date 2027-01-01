#ifndef UI_STATE_ID_HPP
#define UI_STATE_ID_HPP

#include <cstdint>

#include "id.h"

namespace UiStateMachine {

enum class Id : std::uint8_t {
  NONE = ID_NONE,
  HOME,
  SETTING,
  SYSTEM_SETTING,
  FX_EDIT,
  TRACK_EDIT,
  COUNT  // 이 enum은 UiStateId 개수를 표시하는 용도임
};

}

#endif
