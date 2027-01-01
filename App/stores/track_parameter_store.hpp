#ifndef TRACK_PARAMETER_STORE_HPP
#define TRACK_PARAMETER_STORE_HPP

#include "cmsis_os2.h"
#include "enum_map.hpp"
#include "mutex_guard.hpp"
#include "parameter.hpp"
#include "singleton.hpp"
#include "track_index.hpp"
#include "track_parameter_id.hpp"

namespace Store {

using TrackParameterMap =
    EnumMap<Track::ParameterId, ParameterModel::Parameter>;

class TrackParameterStore : public Singleton<TrackParameterStore> {
 public:
  void Reset(osMutexId_t system_parameter_mutex);

  ParameterModel::Parameter& Get(TrackIndex track_index, Track::ParameterId id);

  template <typename Handler>
  void WithParameterLocked(TrackIndex index, Track::ParameterId id,
                           Handler operation) {
    MutexGuard lock{mutex, 500UL};
    if (lock.is_acquired()) {
      operation(track_parameters[index].Get(id));
    }
  }

 private:
  EnumMap<TrackIndex, TrackParameterMap> track_parameters;
  osMutexId_t mutex;
};

}  // namespace Store

#endif
