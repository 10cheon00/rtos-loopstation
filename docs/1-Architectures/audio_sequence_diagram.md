```mermaid
sequenceDiagram
    participant State as 상태 관리 태스크
    participant ISR as ISR
    participant Audio as 오디오 태스크
    participant HW as SAI

    activate State
    Note over State: 설정값/트랙 상태 머신 업데이트
    State -) Audio: 트랙 상태/설정값 전송(덮어쓰기)
    deactivate State

    loop 주기적 실행 (매 약 5.805ms)
        HW -) Audio: 입력 샘플링 버퍼 DMA 전송
        activate HW
        Note over Audio: DMA 완료 대기 (Blocked)
        HW ->> ISR: DMA 완료 인터럽트 발생
        deactivate HW
        ISR -) Audio: DMA 완료 이벤트 전송
        
        activate Audio
        Note over Audio: 마지막 트랙 정보 해석<br>입력, 트랙에 각각 FX 적용
        Audio -) HW: 출력 오디오 버퍼 DMA 전송 시작
        deactivate Audio
    end

```
