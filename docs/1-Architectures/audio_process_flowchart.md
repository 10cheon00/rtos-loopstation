```mermaid
flowchart TD
    Input(["오디오 입력"])
    IFX["IFX A, B, C 적용"]
    TFX["TFX A, B, C 적용"]
    REC{"선택한 트랙이\n녹음 상태인가?"}
    NON_REC["녹음하지 않음"]
    Track_REC[("해당 트랙에 녹음")]
    Mixer((("입력된 오디오 프레임과 재생 상태인 트랙의 오디오 믹스")))
    Output(["오디오 출력"])

    Input -->|샘플링된 오디오 프레임| IFX
    IFX --> REC
    REC -->|예| Track_REC
    REC -->|아니오| NON_REC
    NON_REC --> TFX
    IFX --> Mixer
    Track_REC -->|트랙의 오디오 프레임| TFX
    TFX --> Mixer
    Mixer --> Output
```
