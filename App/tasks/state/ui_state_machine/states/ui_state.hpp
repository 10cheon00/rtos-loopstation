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
#include "ui_state_id.hpp"

namespace UiStateMachine {

using LabelCharArray = std::array<char, DISPLAY_PANEL_LABEL_CAPACITY>;

constexpr LabelCharArray MakePanelLabel(const char* text) {
  LabelCharArray label{};
  if (text == nullptr) {
    return label;
  }

  for (std::size_t i = 0; i + 1 < label.size() && text[i] != '\0'; ++i) {
    label[i] = text[i];
  }
  return label;
}

struct Panel {
  PageGroup* page_group{};
  LabelCharArray label{};
};

class State {
 public:
  State(Id id, Panel panel) : id(id), page_index(0), panel(panel) {}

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

  std::size_t GetPageGroupCount() { return GetPanel().page_group->GetCount(); }

 private:
  const Id id;
  std::size_t page_index;

 public:
  virtual Panel& GetPanel() { return panel; }

  void UpdatePanel(PageGroup& page_group, LabelCharArray label) {
    Panel& panel = GetPanel();
    if (panel.page_group == &page_group && panel.label == label) {
      return;
    }
    panel = {
        .page_group = &page_group,
        .label = label,
    };
    ResetPageIndex();
  }

  Page& GetCurrentPage() { return GetPanel().page_group->GetAt(page_index); }

  LabelCharArray& GetLabel() { return GetPanel().label; }

 private:
  Panel panel;
};

class FixedPanelState : public State {
 public:
  FixedPanelState(Id id, PageGroup& page_group, const char* label)
      : State(id, Panel{&page_group, MakePanelLabel(label)}) {}

  void UpdatePanel(PageGroup& page_group, LabelCharArray label) {
    // NOP;
  }
};

/**
 * 런타임에 속성이 변경될 수 있는 상태임을 의미함.
 */
class DynamicPanelState : public State {
 public:
  DynamicPanelState(Id id, PageGroup& page_group, const char* label)
      : State(id, Panel{&page_group, MakePanelLabel(label)}) {}
};

class NoneState : public FixedPanelState {
 public:
  NoneState(PageGroup& page_group)
      : FixedPanelState(UiStateMachine::Id::NONE, page_group, "NONE") {}
};

class HomeState : public FixedPanelState {
 public:
  HomeState(PageGroup& page_group)
      : FixedPanelState(UiStateMachine::Id::HOME, page_group, "HOME") {}
};

class SettingState : public FixedPanelState {
 public:
  SettingState(PageGroup& page_group)
      : FixedPanelState(UiStateMachine::Id::SETTING, page_group, "SETTING") {}
};

class SystemSettingState : public FixedPanelState {
 public:
  SystemSettingState(PageGroup& page_group)
      : FixedPanelState(UiStateMachine::Id::SYSTEM_SETTING, page_group,
                        "SYSTEM SETTING") {}
};

class FxEditState : public DynamicPanelState {
 public:
  FxEditState(PageGroup& page_group)
      : DynamicPanelState(UiStateMachine::Id::FX_EDIT, page_group,
                          "?Fx ? EDIT") {}
};

class TrackEditState : public DynamicPanelState {
 public:
  TrackEditState(PageGroup& page_group)
      : DynamicPanelState(UiStateMachine::Id::TRACK_EDIT, page_group,
                          "TRACK ? EDIT") {}
};

}  // namespace UiStateMachine

#endif
