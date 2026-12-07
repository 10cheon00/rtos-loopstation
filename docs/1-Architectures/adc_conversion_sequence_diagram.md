```mermaid
sequenceDiagram
    participant HW as 하드웨어 (슬라이더/노브)
    participant ADC as ADC 태스크
    participant State as 상태 관리 태스크

    loop 주기적 실행 (매 10ms)
        Note over ADC: 주기 대기 (Blocked)
        activate ADC
        Note over ADC: 주기 만료 → 태스크 깨어남
        
        ADC ->>+ HW: ADC 폴링 방식으로 변환 시작
        HW -->>- ADC: ADC 변환 완료 및 Raw 데이터 반환
        
        Note over ADC: Raw 데이터 필터링/스케일링
        ADC -) State: 변환된 값 전송
        deactivate ADC
    end

    activate State
    Note over State: ADC 변환된 값 해석,<br>설정값/상태 머신 업데이트
    deactivate State
```
