#include "panel_label_map.hpp"

#include "enum_map.hpp"

namespace PanelLabelMap {

static constexpr const EnumMap<UiStateMachine::Id, const char*> PanelMap = {
    {UiStateMachine::Id::NONE, ""},
    {UiStateMachine::Id::HOME, "HOME"},
    {UiStateMachine::Id::SETTING, "SETTING"},
    {UiStateMachine::Id::SYSTEM_SETTING, "SYSTEM SETTING"},
    {UiStateMachine::Id::FX_EDIT, ""},
    {UiStateMachine::Id::TRACK_EDIT, ""},
};

static constexpr const EnumMap<TrackIndex, const char*> TrackEditPanelMap = {
    {TrackIndex::ONE, "TRACK 1 EDIT"},   {TrackIndex::TWO, "TRACK 2 EDIT"},
    {TrackIndex::THREE, "TRACK 3 EDIT"}, {TrackIndex::FOUR, "TRACK 4 EDIT"},
    {TrackIndex::FIVE, "TRACK 5 EDIT"},
};

static constexpr const EnumMap<Fx::Section, EnumMap<Fx::Slot, const char*>>
    FxEditPanelMap = {{Fx::Section::IFX,
                       {
                           {Fx::Slot::A, "IFX A EDIT"},
                           {Fx::Slot::B, "IFX B EDIT"},
                           {Fx::Slot::C, "IFX C EDIT"},
                       }},
                      {Fx::Section::TFX,
                       {
                           {Fx::Slot::A, "TFX A EDIT"},
                           {Fx::Slot::B, "TFX B EDIT"},
                           {Fx::Slot::C, "TFX C EDIT"},
                       }}};

const char* Get(UiStateMachine::Id id) { return PanelMap[id]; }

const char* Get(TrackIndex track_index) {
  return TrackEditPanelMap[track_index];
}

const char* Get(Fx::Section fx_section, Fx::Slot fx_slot) {
  return FxEditPanelMap[fx_section][fx_slot];
}

}  // namespace PanelLabelMap