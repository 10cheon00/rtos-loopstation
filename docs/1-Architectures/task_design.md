# 태스크 설계

이 프로젝트에서 사용하는 태스크들은 아래 표와 같다.

| 태스크명 | 우선순위 (CMSIS-V2) | 주기 / 트리거 | 스택 크기 (Words / Bytes) | 주요 역할 |
| :--- | :---: | :---: | :---: | :--- |
| `systemTask` | **55** (`Realtime7`) | 이벤트 / 시스템 상태 감시 | 1024 Words (4096 B) | 시스템 전체 초기화 (`SystemTask_Init`) |
| `audioTask` | **40** (`High`) | DMA 완료 / 큐 수신 | 128 Words (512 B) | 오디오 데이터 스트리밍 및 사운드 출력 제어, 오디오 효과 처리 (`AudioTask_Init`) |
| `inputTask` | **32** (`AboveNormal`) | 폴링(주기적) / EXTI 인터럽트 | 128 Words (512 B) | 버튼, 엔코더 입력 감지 및 디바운싱 (`InputTask_Init`) |
| `adcInputTask` | **32** (`AboveNormal`) | 주기적 샘플링 / ADC 완료 | 128 Words (512 B) | ADC 채널 데이터 수집 (`AdcInputTask_Init`) |
| `stateTask` | **24** (`Normal`) | 메시지 큐 / 이벤트 플래그 | 1024 Words (4096 B) | 시스템 상태 머신(FSM) 관리 및 비즈니스 로직 처리 (`StateTask_Init`) |
| `displayTask` | **16** (`BelowNormal`) | 주기적 갱신 / 렌더링 이벤트 | 512 Words (2048 B) | LCD 화면, 트랙 LED와 FX LED 제어 (`DisplayTask_Init`) |
| `defaultTask` | **8** (`Low`) | Idle / 백그라운드 루프 | 128 Words (512 B) | 기본 유휴 태스크 및 보조 백그라운드 작업 (`StartDefaultTask`) |

# 태스크간 통신

## SystemTask --> [*]
* **통신 객체:** `system_init_event` (EventFlag)
* **전달 데이터:** 시스템 초기화 완료 
* **발생 시점:** 하드웨어 라이브러리 초기화와 뮤텍스를 사용한 저장소들의 초기화 완료
* **동작 방식:** 비동기 이벤트 전파 (Non-blocking Set / 각 태스크에서 대기)

## AdcInputTask --> StateTask
* **통신 객체:** `state_event_queue` (MessageQueue)
* **전달 데이터:** Adc변환 이벤트
* **발생 시점:** 주기적인 Adc 변환의 완료
* **동작 방식:** 송신 Blocking (`timeout: 500ms`) / 수신 Blocking (`osWaitForever`)

## InputTask --> StateTask
* **통신 객체:** `state_event_queue` (MessageQueue)
* **전달 데이터:** 버튼 이벤트 or 엔코더 이벤트
* **발생 시점:** 버튼이 눌렸거나 엔코더가 회전 또는 눌렸을 때
* **동작 방식:** 송신 Blocking (`timeout: 500ms`) / 수신 Blocking (`osWaitForever`)

## StateTask --> DisplayTask
* **통신 객체:** `display_event_queueMailbox` (MessageQueue, size=1)
* **전달 데이터:** 최신 화면, LED 제어 데이터
* **발생 시점:** 큐에서 읽은 메시지를 해석한 후 처리를 마쳤을 때
* **동작 방식:** 송신 Non-blocking (`timeout: 0ms`) / 수신 Non-blocking (`timeout: 0ms`)

## StateTask --> AudioTask
* **통신 객체:** `audio_event_queueMailbox` (MessageQueue, size=1)
* **전달 데이터:** 각 트랙 상태 머신의 상태, 오디오 설정 정보
* **발생 시점:** 큐에서 읽은 메시지를 해석한 후 처리를 마쳤을 때
* **동작 방식:** 송신 Non-blocking (`timeout: 0ms`) / 수신 Non-blocking (`timeout: 0ms`)

# ISR과 태스크간 통신

## ISR --> InputTask
* **인터럽트 소스:** 하드웨어 트리거 원인 (`EXTI0_IRQn` 버튼 상승 에지)
* **통신 객체 / API:** `xQueueSendFromISR()`
* **전달 내용:** 트리거 원인의 GPIO 핀 번호 전달

## ISR --> StateTask
* **인터럽트 소스:** 소프트웨어 타이머(`loopSyncTimer`) 만료
* **통신 객체 / API:** `xQueueSendFromISR()`
* **전달 내용:** 빈 메세지?(예약된 전이가 실행되어야할 시간이 지났음을 알림)

## ISR --> AudioTask
* **인터럽트 소스:** SAI DMA 변환 완료
* **통신 객체 / API:** `xQueueSendFromISR()`
* **전달 내용:** DMA 송수신 절반 또는 전체 완료 결과 전달
