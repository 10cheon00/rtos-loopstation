#ifndef UI_STATE_POINTER_MAP_HPP
#define UI_STATE_POINTER_MAP_HPP

#include "ui_state.hpp"
#include "ui_state_id.hpp"

namespace UiStateMap {

using namespace UiStateMachine;

State& Get(Id ui_state_id);

}  // namespace UiStateMap

#endif
