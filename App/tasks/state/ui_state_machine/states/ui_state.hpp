#ifndef UI_STATE_HPP
#define UI_STATE_HPP

#include <array>
#include <cstdbool>
#include <cstdint>

#include "display_messages.h"
#include "enum_map.hpp"
#include "page.hpp"
#include "page_group.hpp"
#include "page_navigation_bitset.hpp"
#include "panel_label_map.hpp"
#include "ui_state_id.hpp"

namespace UiStateMachine {

struct Panel {};

class State {
 public:
  State(Id id, PageGroup* page_group)
      : id(id), page_group(page_group), page_index(0) {
    label = PanelLabelMap::Get(id);
  }

  const Id GetId() { return this->id; }

  const std::size_t GetPageIndex() const { return page_index; }

  void ResetPageIndex() { page_index = 0; }

  void IncreasePageIndex() {
    if (CanIncreasePageIndex()) {
      page_index++;
    }
  }

  void DecreasePageIndex() {
    if (CanDecreasePageIndex()) {
      page_index--;
    }
  }

  bool CanIncreasePageIndex() { return page_index + 1 < GetPageGroupCount(); }

  bool CanDecreasePageIndex() { return page_index > 0; }

  PageNavigationBitset GetPageNavigationBitset() {
    PageNavigationBitset bitset;
    if (CanDecreasePageIndex()) {
      bitset |= PageNavigation::LEFT_ARROW;
    }
    if (CanIncreasePageIndex()) {
      bitset |= PageNavigation::RIGHT_ARROW;
    }
    return bitset;
  }

  std::size_t GetPageGroupCount() { return page_group->GetCount(); }

  void SetPanelLabel(const char* label) { this->label = label; }

  void SetPageGroup(PageGroup& page_group) {
    this->page_group = &page_group;
  }

  Page& GetCurrentPage() { return page_group->GetAt(page_index); }

  const char* GetLabel() { return label; }

 private:
  const Id id;
  PageGroup* page_group;
  std::size_t page_index;
  const char* label;
};

class NoneState : public State {
 public:
  NoneState(PageGroup& page_group)
      : State(UiStateMachine::Id::NONE, &page_group) {}
};

class HomeState : public State {
 public:
  HomeState(PageGroup& page_group)
      : State(UiStateMachine::Id::HOME, &page_group) {}
};

class SettingState : public State {
 public:
  SettingState(PageGroup& page_group)
      : State(UiStateMachine::Id::SETTING, &page_group) {}
};

class SystemSettingState : public State {
 public:
  SystemSettingState(PageGroup& page_group)
      : State(UiStateMachine::Id::SYSTEM_SETTING, &page_group) {}
};

class FxEditState : public State {
 public:
  FxEditState(PageGroup& page_group)
      : State(UiStateMachine::Id::FX_EDIT, &page_group) {}
};

class TrackEditState : public State {
 public:
  TrackEditState(PageGroup& page_group)
      : State(UiStateMachine::Id::TRACK_EDIT, &page_group) {}
};

}  // namespace UiStateMachine

#endif
