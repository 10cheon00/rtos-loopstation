#include "track_parameter_store.hpp"

#include "mutex_guard.hpp"
#include "parameter_value.hpp"

namespace Store {

using namespace ParameterModel;

static constexpr TrackParameterMap initial_parameters{
    {
        Track::ParameterId::NONE,
        ValueVariant(),
    },
    {
        Track::ParameterId::REVERSE,
        ValueVariant(ToggleValue(false)),
    },
    {
        Track::ParameterId::PLAY_LEVEL,
        ValueVariant(UnsignedRangeValue(0, 100, 100)),
    },
};

void TrackParameterStore::Reset(osMutexId_t mutex) {
  for (TrackIndex track_index : TrackIndexArray) {
    track_parameters[track_index] = initial_parameters;
  }
  this->mutex = mutex;
}

ParameterModel::Parameter& TrackParameterStore::Get(TrackIndex track_index,
                                                    Track::ParameterId id) {
  MutexGuard lock{mutex, 500UL};
  if (lock.is_acquired()) {
    return track_parameters.Get(track_index).Get(id);
  }
  return track_parameters.Get(track_index).Get(Track::ParameterId::NONE);
}

}  // namespace Store
