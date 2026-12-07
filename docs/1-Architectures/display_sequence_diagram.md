```mermaid
sequenceDiagram
    participant State as 상태 관리 태스크
    participant Display as 디스플레이 태스크
    participant HW as 하드웨어

    activate State
    Note over State: 설정값/상태 머신 업데이트
    State -) Display: 화면/LED 정보 전송(덮어쓰기)
    deactivate State

    loop 주기적 실행 (매 25ms)
        Note over Display: 다음 주기까지 대기 (Blocked)
        activate Display
        Note over Display: 주기 만료 → 태스크 깨어남<br>마지막 화면/LED 정보 해석
        
        Display ->> HW: LCD 패널 업데이트
        Display ->> HW: LED 색깔 업데이트
        deactivate Display
    end
```
