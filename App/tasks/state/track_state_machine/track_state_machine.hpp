#ifndef TRACK_STATE_MACHINE_HPP
#define TRACK_STATE_MACHINE_HPP

#include <functional>

#include "track_state.hpp"
#include "track_state_machine_context.hpp"
#include "track_state_map.hpp"
#include "track_state_transition_condition.hpp"

namespace TrackStateMachine {

using namespace TrackStatePointerMap;

class StateMachine {
 public:
  StateMachine(Context& context, Id id)
      : current_state(Get(id)), context(context) {}

  State& GetCurrentState() const { return current_state.get(); }
  Context& GetContext() const { return this->context; }

  void TryTransition(ActionId action_id,
                     TransitionCondition transition_condition) {
    Transition(current_state.get().GetNextStateIdFrom(action_id,
                                                      transition_condition));
  }

  void Transition(Id next_state_id) {
    if (next_state_id == Id::NONE) {
      // TODO:
      // 전이가 안된 경우에 대해 예외처리 하기
      return;
    }
    current_state = Get(next_state_id);
    current_state.get().OnEnter(this->context);
  }

 private:
  std::reference_wrapper<State> current_state;
  Context& context;
};

}  // namespace TrackStateMachine

#endif
