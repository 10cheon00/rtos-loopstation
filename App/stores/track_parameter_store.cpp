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
    {
        Track::ParameterId::PAN,  // TODO: -50 ~ 50이지 않나
        ValueVariant(UnsignedRangeValue(0, 100, 100)),
    },
    {
        Track::ParameterId::ONE_SHOT,
        ValueVariant(ToggleValue(false)),
    },
    {
        Track::ParameterId::APPLY_TFX,
        ValueVariant(ToggleValue(true)),
    },
    {
        Track::ParameterId::PLAY_MODE,  // TODO: 싱글/멀티인데
        ValueVariant(ToggleValue(true)),
    },
    {
        Track::ParameterId::START_MODE,  // TODO: 페이드인/즉시 시작
        ValueVariant(ToggleValue(true)),
    },
    {
        Track::ParameterId::STOP_MODE,  // TODO: 페이드아웃/즉시 정지
        ValueVariant(ToggleValue(true)),
    },
    {
        Track::ParameterId::MEASURE,
        ValueVariant(RateValue(
            0, 100, 100)),  // TODO: 음표와 숫자를 혼합한 타입으로 변경해야함
    },
    {
        Track::ParameterId::LOOP_SYNC,
        ValueVariant(ToggleValue(true)),
    },
    {
        Track::ParameterId::TEMPO_SYNC,
        ValueVariant(ToggleValue(true)),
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
