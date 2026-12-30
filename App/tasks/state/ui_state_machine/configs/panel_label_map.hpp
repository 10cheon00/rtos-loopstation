#ifndef UI_PANEL_LABEL_HPP
#define UI_PANEL_LABEL_HPP

#include "fx_section.hpp"
#include "fx_slot.hpp"
#include "track_index.hpp"
#include "ui_state_id.hpp"

namespace PanelLabelMap {

const char* Get(UiStateMachine::Id);
const char* Get(TrackIndex track_index);
const char* Get(Fx::Section fx_section, Fx::Slot fx_slot);

}  // namespace PanelLabelMap

#endif
