```mermaid
sequenceDiagram
    participant HW as 하드웨어(버튼, 엔코더)
    participant ISR as ISR
    participant Input as 입력 태스크
    participant State as 상태 관리 태스크

    HW ->> ISR: 버튼/엔코더 입력 발생
    ISR ->> Input: 하드웨어 정보 전송
    activate Input
    Note over Input: 하드웨어 정보 해석, <br>입력 이벤트 구분
    Input ->> State: 입력 이벤트 전송
    deactivate Input
    activate State
    Note over State: 입력 이벤트 해석,<br>설정값/상태 머신 업데이트
    deactivate State


```
