```mermaid
stateDiagram-v2
    state "트랙이 비어있음" as IDLE
    state "트랙에 녹음중임" as RECORDING
    state "녹음된 트랙 재생" as PLAYING
    state "트랙 재생 정지" as STOPPED
    state "녹음된 트랙에 덧녹음" as OVERDUBBING

    [*] --> IDLE
    IDLE --> RECORDING : 재생/녹음 버튼
    RECORDING --> PLAYING : 재생/녹음 버튼
    PLAYING --> OVERDUBBING : 재생/녹음 버튼
    OVERDUBBING --> PLAYING : 재생/녹음 버튼
    STOPPED --> PLAYING : 재생/녹음 버튼
    PLAYING --> IDLE : 정지 버튼 n초 홀드
    STOPPED --> IDLE : 정지 버튼 n초 홀드
    RECORDING --> STOPPED : 정지 버튼
    OVERDUBBING --> STOPPED : 정지 버튼
    PLAYING --> STOPPED : 정지 버튼
```
