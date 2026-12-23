#ifndef PAGE_SLOT_SNAPSHOT_HPP
#define PAGE_SLOT_SNAPSHOT_HPP

#include <variant>

#include "menu_icon_encoding.hpp"
#include "parameter.hpp"

struct MenuSlotSnapshot {
  MenuIconEncoding menu_icon_encoding;
  const char* label;
};

struct ParameterSlotSnapshot {
  ParameterModel::Parameter parameter;
  const char* label;
};

using PageSlotSnapshotVariant =
    std::variant<MenuSlotSnapshot, ParameterSlotSnapshot, std::monostate>;

#endif
