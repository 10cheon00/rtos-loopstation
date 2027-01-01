#ifndef UI_RENDERER_HPP
#define UI_RENDERER_HPP

#include <cstdint>

#include "page_navigation_bitset.hpp"
#include "page_slot_snapshot.hpp"
#include "slot_index.hpp"
#include "ui_renderer_configs.hpp"

namespace UiRenderer {

enum class Status : std::uint8_t {
  OK = 0,
  ERROR,
};

Status DrawPanelHeader(const char* panel_name, PageNavigationBitset flag);
void DrawTempo(float bpm);
Status DrawPageSlot(PageSlotSnapshotVariant& variant, SlotIndex slot_index);

}  // namespace UiRenderer

#endif
