#ifndef TRACK_STATE_HPP
#define TRACK_STATE_HPP

#include <cstdint>

#include "enum_map.hpp"
#include "id.h"
#include "track_state_id.hpp"
#include "track_state_machine_context.hpp"

namespace TrackStateMachine {

enum class ActionId : std::uint8_t {
  NONE = ID_NONE,
  ENTER_RECORD_PLAY,
  ENTER_STOP,
  ENTER_RESET,
  COUNT,
};

struct TransitionIdPair {
  Id direct_transition_id;
  Id reserved_transition_id;
};

using TransitionEntry = EnumEntry<ActionId, TransitionIdPair>;
using TransitionEntryArray =
    std::array<TransitionEntry, static_cast<size_t>(ActionId::COUNT)>;

class State {
 protected:
  explicit State(Id id, std::initializer_list<TransitionEntry> transition_entries)
      : id(id), transition_table(transition_entries) {}

 public:
  const TransitionIdPair GetTransitionIdPairFromActionId(ActionId action_id) const {
    return this->transition_table[action_id];
  }

  virtual void OnEnter(Context& context) {}
  const Id GetId() { return this->id; }

 private:
  const Id id;
  const EnumMap<ActionId, TransitionIdPair> transition_table;
};

}  // namespace TrackStateMachine

#endif
