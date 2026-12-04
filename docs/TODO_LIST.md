---
last_modified: 2026-12-04
---

## 활성

- Mcp23017 모듈 일부가 초기화되지 않을 경우 로그 남기기 ([App/drivers/mcp23017/mcp23017.cpp:77](../App/drivers/mcp23017/mcp23017.cpp#L77))
- 파라미터가 50개 이상이면 저장소와 ParameterId를 패널별로 분리하기 ([App/stores/system_parameter_store.hpp:14](../App/stores/system_parameter_store.hpp#L14))
- 하드웨어에 등록된 ADC 채널에 대해서만 순회하도록 임시 수정하기 ([App/tasks/adc_input/configs/adc_rank_to_knob_map.cpp:22](../App/tasks/adc_input/configs/adc_rank_to_knob_map.cpp#L22))
- 오디오 DMA 오류 상태의 예외 처리 구현하기 ([App/tasks/audio/audio_task.cpp:250](../App/tasks/audio/audio_task.cpp#L250))
- LPF 처리에 필요한 정보를 전달하도록 수정하기 ([App/tasks/audio/dsp/dsp_dispatcher.cpp:14](../App/tasks/audio/dsp/dsp_dispatcher.cpp#L14))
- rate가 음표일 때 BPM을 얻어와 계산하기 ([App/tasks/audio/dsp/fx/dsp_fx_lpf.cpp:63](../App/tasks/audio/dsp/fx/dsp_fx_lpf.cpp#L63))
- 음표와 숫자를 혼합한 타입으로 변경하기 ([App/tasks/audio/fx/fx_variant.hpp:17](../App/tasks/audio/fx/fx_variant.hpp#L17))
- 초기화 단계 오류 발생 시 처리 흐름을 요구사항에 정의하기 ([App/tasks/display/display_task.cpp:97](../App/tasks/display/display_task.cpp#L97))
- FX LED 출력 코드 수정하기 ([App/tasks/display/display_task.cpp:177](../App/tasks/display/display_task.cpp#L177))
- 패널 이동 화살표 표시 자동화 검토하기 ([App/tasks/display/ui_renderers/ui_renderer.cpp:65](../App/tasks/display/ui_renderers/ui_renderer.cpp#L65))
- RATE_SLIDER 값을 4, 2, 1, 1/2~1/16, 0~100 형식으로 출력하기 ([App/tasks/display/ui_renderers/ui_renderer.cpp:192](../App/tasks/display/ui_renderers/ui_renderer.cpp#L192))
- RATE SLIDER형 파라미터 위젯 구현하기 ([App/tasks/display/ui_renderers/ui_renderer.cpp:232](../App/tasks/display/ui_renderers/ui_renderer.cpp#L232))
- 입력·상태 이벤트 큐를 InputTaskContext에 넣기 ([App/tasks/input/input_task.cpp:46](../App/tasks/input/input_task.cpp#L46))
- 버튼 입력 이벤트를 디바운싱하여 잘못된 입력 전달을 방지하기 ([App/tasks/input/input_task.cpp:156](../App/tasks/input/input_task.cpp#L156))
- 디스플레이 스냅샷 생성 코드의 의존성 낮추기 ([App/tasks/state/event_snapshot_updater.cpp:41](../App/tasks/state/event_snapshot_updater.cpp#L41))
- 각 큐에 초기값 넣기 ([App/tasks/state/state_task.cpp:107](../App/tasks/state/state_task.cpp#L107))
- 0.25초보다 짧은 트랙의 BPM 계산 문제를 녹음 상태 전이 시 검사하기 ([App/tasks/state/state_task.cpp:408](../App/tasks/state/state_task.cpp#L408))
- LoopQuantization 대신 LoopSync 용어 사용하기 ([App/tasks/state/state_task_context.hpp:29](../App/tasks/state/state_task_context.hpp#L29))
- Id::NONE 상태를 nullptr 대신 더미 상태로 관리하기 ([App/tasks/state/track_state_machine/configs/track_state_pointer_map.cpp:329](../App/tasks/state/track_state_machine/configs/track_state_pointer_map.cpp#L329))
- UI 상태 머신과 용어 일치시키기 ([App/tasks/state/track_state_machine/configs/track_state_pointer_map.hpp:13](../App/tasks/state/track_state_machine/configs/track_state_pointer_map.hpp#L13))
- 전이되지 않은 경우의 예외 처리 구현하기 ([App/tasks/state/track_state_machine/track_state_machine.hpp:33](../App/tasks/state/track_state_machine/track_state_machine.hpp#L33))
- RateValue의 숫자 범위를 음표 + 1~100에서 음표 + 0~100으로 변경하기 ([App/types/parameter/values/parameter_rate_value.hpp:16](../App/types/parameter/values/parameter_rate_value.hpp#L16))

## 완료

- 단순 스냅샷 생성 함수들을 하위 모듈 파일로 이동하기 ([App/tasks/state/state_task.cpp:82](../App/tasks/state/state_task.cpp#L82))
- 인자 검사 후 context 초기화 로직을 context로 이동하기 ([App/tasks/state/state_task.cpp:106](../App/tasks/state/state_task.cpp#L106))
- 정지 버튼을 길게 누르면 트랙을 초기화하도록 처리하기 ([App/tasks/state/state_task.cpp:262](../App/tasks/state/state_task.cpp#L262))
- last_beat_ticks를 계산하는 구조 설계하기 ([App/tasks/state/state_task.cpp:488](../App/tasks/state/state_task.cpp#L488))
- 미작성 조건의 전이 규칙을 확정한 뒤 ENTER_RECORD_PLAY 전이 맵에 추가하기 ([App/tasks/state/track_state_machine/configs/track_state_pointer_map.cpp:134](../App/tasks/state/track_state_machine/configs/track_state_pointer_map.cpp#L134))
- 미작성 조건의 전이 규칙을 확정한 뒤 ENTER_STOP 전이 맵에 추가하기 ([App/tasks/state/track_state_machine/configs/track_state_pointer_map.cpp:145](../App/tasks/state/track_state_machine/configs/track_state_pointer_map.cpp#L145))
