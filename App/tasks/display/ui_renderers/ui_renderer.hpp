#ifndef UI_RENDERER_HPP
#define UI_RENDERER_HPP

#include <cstdint>

#include "page_navigation_bitset.hpp"
#include "page_slot_snapshot.hpp"
#include "slot_index.hpp"

extern const uint8_t u8g2_font_ref4x5_prop_v4_tr[];

namespace UiRenderer {

inline constexpr uint8_t CHARACTER_HEIGHT = 5;
inline constexpr uint8_t PANEL_LABEL_HEIGHT = CHARACTER_HEIGHT + 1;
inline constexpr uint8_t PANEL_LABEL_LINE_Y = PANEL_LABEL_HEIGHT + 1;

enum class Status : std::uint8_t {
  OK = 0,
  ERROR,
};

Status DrawPanelLayout(const char* panel_name, PageNavigationBitset flag);
Status DrawPageSlot(PageSlotSnapshotVariant& variant, SlotIndex slot_index);

}  // namespace UiRenderer

#endif
