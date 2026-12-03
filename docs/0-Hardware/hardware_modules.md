---
title: 하드웨어 모듈 목록
version: 1.0.1
change_history:
  - date: 2026-07-11
    version: 0.1.0
    summary: V 모델 문서 구조의 하드웨어 단계에 맞춰 사용 모듈, peripheral, pinout, 비고를 표로 정리함
  - date: 2026-07-11
    version: 0.2.0
    summary: 요구사항의 제어부, FX부, 트랙부 용어에 맞춰 하드웨어 모듈을 재분류함
  - date: 2026-07-11
    version: 0.3.0
    summary: FX부와 트랙부의 버튼 및 포텐셔미터 구성을 실제 조작명 기준으로 수정함
  - date: 2026-07-15
    version: 0.4.0
    summary: MCP23017 INTA와 MCU EXTI 연결 및 버튼 인터럽트 용도를 추가함
  - date: 2026-12-02
    version: 1.0.0
    summary: PCB 기준으로 모듈과 핀 연결을 갱신하고 INMP441을 대체하는 XLR·TS472·PCM1802 입력부를 추가함
  - date: 2026-12-03
    version: 1.0.1
    summary: peripheral 연결 pinout 열을 핀별 줄바꿈으로 정리함
---

# 하드웨어 모듈 목록

이 문서는 Loop Station 프로젝트의 PCB에 사용한 하드웨어 모듈과 FK743M2-IIT6 보드의 STM32 연결 정보를 [PCB 핀 매핑](../../pcb/pcb_pin_mapping.md)에 따라 정리한다.
하나의 모듈이 여러 구역의 역할을 함께 담당하는 경우에는 각 구역 표에 중복 기재한다. MCP23017은 전체 PCB에서 U5(`0x21`), U3(`0x23`), U2(`0x25`), U4(`0x27`)의 총 4개이며, 주소는 7비트 기준이다.
버튼의 논리 기능은 PCB 배선만으로 확정하지 않고 레퍼런스와 물리적 위치로 구분한다. 배선 정보는 거버와 부품 자료 대조 결과이며 실물 동작 검증 결과는 아니다. SD 카드와 SWD는 캐리어 PCB 핀 매핑의 조사 범위 밖이므로 기존 보드 연결 정보를 유지한다.

## 1. 제어부

제어부는 패널 탐색, 선택, 값 조절과 같이 시스템 조작의 기준이 되는 입력을 담당한다.

| 모듈명 | 연결 peripheral | peripheral 연결 pinout | 비고 |
| --- | --- | --- | --- |
| MCP23017 U5 / `0x21` | `I2C1`, `GPIO EXTI` | `PB8 / I2C1_SCL`<br>`PB7 / I2C1_SDA`<br>`INTB -> PI11 / EXTI11`<br>`GPA2 -> U17`<br>`GPB2 -> U18` | 왼쪽 조작부의 왼쪽/오른쪽 택트 버튼 입력이다. 전원은 3.3 V다. 각 MCP23017은 A/B 중 한 인터럽트만 MCU에 연결되므로 양쪽 포트 입력 변경을 수신하려면 `IOCON.MIRROR=1`을 설정하고 EXTI 수신 후 I2C로 상태를 읽는다. |
| MCP23017 U3 / `0x23` | `I2C1`, `GPIO EXTI` | `PB8 / I2C1_SCL`<br>`PB7 / I2C1_SDA`<br>`INTA -> PI0 / EXTI0`<br>`GPA0 -> U22`<br>`GPB0 -> U27`<br>`GPA1 -> U26`<br>`GPB1 -> U23`<br>`GPB2 -> U11 SW`<br>`GPA2 -> U12 SW`<br>`GPB3 -> U13 SW`<br>`GPA3 -> U14 SW` | 오른쪽 2×3 버튼 배열의 아래쪽 왼쪽/위쪽 왼쪽/위쪽 가운데/아래쪽 가운데 입력과 엔코더 푸시 4개를 담당한다. 전원은 3.3 V이며 `IOCON.MIRROR=1`을 사용한다. |
| MCP23017 U4 / `0x27` | `I2C1`, `GPIO EXTI` | `PB8 / I2C1_SCL`<br>`PB7 / I2C1_SDA`<br>`INTB -> PF8 / EXTI8`<br>`GPA2 -> U21`<br>`GPB2 -> U20`<br>`GPA3 -> U25`<br>`GPB3 -> U24` | 오른쪽 조작부의 오른쪽/왼쪽 택트 버튼과 오른쪽 2×3 배열의 위쪽 오른쪽/아래쪽 오른쪽 버튼 입력이다. 전원은 3.3 V이며 `IOCON.MIRROR=1`을 사용한다. |
| EC11L1525G01 로터리 엔코더 U11 | `TIM3`, MCP23017 GPIO | `PB4 / TIM3_CH1 / A`<br>`PB5 / TIM3_CH2 / B`<br>U3 `GPB2 / SW` | 왼쪽부터 엔코더 1이다. A/B 공통 C는 GND이며 A/B 및 푸시에 2.2 kΩ 외부 풀업(R7/R9/R8)이 있다. |
| EC11L1525G01 로터리 엔코더 U12 | `TIM2`, MCP23017 GPIO | `PA15 / TIM2_CH1 / A`<br>`PB3 / TIM2_CH2 / B`<br>U3 `GPA2 / SW` | 왼쪽부터 엔코더 2이다. A/B 공통 C는 GND이며 A/B 및 푸시에 2.2 kΩ 외부 풀업(R10/R12/R11)이 있다. |
| EC11L1525G01 로터리 엔코더 U13 | `TIM8`, MCP23017 GPIO | `PC6 / TIM8_CH1 / A`<br>`PC7 / TIM8_CH2 / B`<br>U3 `GPB3 / SW` | 왼쪽부터 엔코더 3이다. A/B 공통 C는 GND이며 A/B 및 푸시에 2.2 kΩ 외부 풀업(R13/R15/R14)이 있다. |
| EC11L1525G01 로터리 엔코더 U14 | `TIM5`, MCP23017 GPIO | `PH10 / TIM5_CH1 / A`<br>`PH11 / TIM5_CH2 / B`<br>U3 `GPA3 / SW` | 왼쪽부터 엔코더 4이다. A/B 공통 C는 GND이며 A/B 및 푸시에 2.2 kΩ 외부 풀업(R16/R18/R17)이 있다. |

## 2. FX부

FX부는 FX 활성화와 FX 파라미터 조작 입력을 담당한다. PCB의 좌우 TS5 스위치와 두 노브는 물리적 위치로 구분하며 IFX/TFX 등 논리 기능의 대응은 별도 확인한다.

| 모듈명 | 연결 peripheral | peripheral 연결 pinout | 비고 |
| --- | --- | --- | --- |
| MCP23017 U5 / `0x21`, TS5 스위치 x3 | `I2C1`, `GPIO EXTI` | `PB8 / I2C1_SCL`<br>`PB7 / I2C1_SDA`<br>`INTB -> PI11 / EXTI11`<br>`GPB5 -> U43 SW`<br>`GPB4 -> U44 SW`<br>`GPA3 -> U45 SW` | 왼쪽 TS5 3개의 왼쪽/가운데/오른쪽 스위치 입력이다. 스위치는 GND로 닫히며 필요에 따라 내부 풀업을 사용한다. `IOCON.MIRROR=1`로 A/B 포트 인터럽트를 결합한다. |
| MCP23017 U4 / `0x27`, TS5 스위치 x3 | `I2C1`, `GPIO EXTI` | `PB8 / I2C1_SCL`<br>`PB7 / I2C1_SDA`<br>`INTB -> PF8 / EXTI8`<br>`GPB6 -> U46 SW`<br>`GPB5 -> U47 SW`<br>`GPB4 -> U48 SW` | 오른쪽 TS5 3개의 왼쪽/가운데/오른쪽 스위치 입력이다. 스위치는 GND로 닫히며 필요에 따라 내부 풀업을 사용한다. `IOCON.MIRROR=1`로 A/B 포트 인터럽트를 결합한다. |
| 포텐셔미터 x2 / KNOB1, KNOB2 | `ADC1` | `PA1 / ADC1_INP17 / KNOB1`<br>`PC0 / ADC1_INP10 / KNOB2` | 좌우 노브의 와이퍼 입력이다. ADC 채널 번호와 DMA 버퍼의 변환 순서는 별개다. |

## 3. 트랙부

트랙부는 트랙 조작, 트랙 상태 표시, 트랙 볼륨 조작 입력을 담당한다. 트랙 번호는 PCB의 왼쪽부터 1~5로 구분한다.

| 모듈명 | 연결 peripheral | peripheral 연결 pinout | 비고 |
| --- | --- | --- | --- |
| MCP23017 U2 / `0x25` | `I2C1`, `GPIO EXTI` | `PB8 / I2C1_SCL`<br>`PB7 / I2C1_SDA`<br>`INTA -> PH4 / EXTI4`<br>`GPB4 -> U28 / 트랙 1 위`<br>`GPA4 -> U29 / 트랙 1 가운데`<br>`GPB3 -> U30 / 트랙 1 아래`<br>`GPA3 -> U31 / 트랙 2 위`<br>`GPB2 -> U32 / 트랙 2 가운데`<br>`GPA2 -> U33 / 트랙 2 아래` | 트랙 1~2의 택트 버튼 6개 입력이다. `IOCON.MIRROR=1`로 A/B 포트 인터럽트를 결합한다. 위/가운데/아래 버튼의 녹음·재생·정지 등 논리 기능은 별도 확인한다. |
| MCP23017 U3 / `0x23` | `I2C1`, `GPIO EXTI` | `PB8 / I2C1_SCL`<br>`PB7 / I2C1_SDA`<br>`INTA -> PI0 / EXTI0`<br>`GPA5 -> U34 / 트랙 3 위`<br>`GPA6 -> U35 / 트랙 3 가운데`<br>`GPB6 -> U36 / 트랙 3 아래`<br>`GPB5 -> U37 / 트랙 4 위`<br>`GPA4 -> U38 / 트랙 4 가운데`<br>`GPB4 -> U39 / 트랙 4 아래` | 트랙 3~4의 택트 버튼 6개 입력이다. `IOCON.MIRROR=1`로 A/B 포트 인터럽트를 결합한다. |
| MCP23017 U4 / `0x27` | `I2C1`, `GPIO EXTI` | `PB8 / I2C1_SCL`<br>`PB7 / I2C1_SDA`<br>`INTB -> PF8 / EXTI8`<br>`GPB0 -> U40 / 트랙 5 위`<br>`GPA1 -> U41 / 트랙 5 가운데`<br>`GPB1 -> U42 / 트랙 5 아래` | 트랙 5의 택트 버튼 3개 입력이다. `IOCON.MIRROR=1`로 A/B 포트 인터럽트를 결합한다. |
| 슬라이드 포텐셔미터 x5 / SLIDER1~5 | `ADC1` | `PA0 / ADC1_INP16 / SLIDER1`<br>`PA2 / ADC1_INP14 / SLIDER2`<br>`PA5 / ADC1_INP19 / SLIDER3`<br>`PA6 / ADC1_INP3 / SLIDER4`<br>`PC4 / ADC1_INP4 / SLIDER5` | 트랙 1~5 볼륨 조절용 슬라이더의 와이퍼 입력이다. ADC 채널 번호를 DMA 버퍼 인덱스로 사용하지 않는다. |
| XL-5050RGBW-2812B-HM x5 / RGB_LED1~5 | `TIM16`, 74AHCT1G125 | `PF6 / TIM16_CH1 -> U16 A`<br>`U16 Y -> R19 330 Ω -> RGB_LED1 DIN`<br>`RGB_LED1 DOUT -> RGB_LED2 DIN`<br>`RGB_LED2 DOUT -> RGB_LED3 DIN`<br>`RGB_LED3 DOUT -> RGB_LED4 DIN`<br>`RGB_LED4 DOUT -> RGB_LED5 DIN` | 트랙별 RGB LED 5개가 직렬 연결되어 MCU 데이터 핀 하나를 공유한다. 상세 전원 및 레벨 변환 연결은 표시부와 같다. |

## 4. 표시부

표시부는 LCD 화면 출력과 LED 피드백 출력을 담당한다.

| 모듈명 | 연결 peripheral | peripheral 연결 pinout | 비고 |
| --- | --- | --- | --- |
| GMG12864-06D LCD U15 | `SPI2`, `GPIO` | `PB10 / SPI2_SCK`<br>`PC1 / SPI2_MOSI`<br>`PD3 / GPIO_Output / CS`<br>`PD5 / GPIO_Output / RST`<br>`PD7 / GPIO_Output / DC` | SPI 송신 전용이며 MISO 배선은 없다. U15의 왼쪽부터 6·8번째 패드에 3.3 V가 연결된다. 패드 순번은 제조사 커넥터 핀 번호가 아닌 PCB상의 위치 기준이다. |
| MCP23017 U5 / `0x21`, TS5 LED x3 | `I2C1`, `GPIO EXTI` | `PB8 / I2C1_SCL`<br>`PB7 / I2C1_SDA`<br>`INTB -> PI11 / EXTI11`<br>`GPA5 -> R1 -> U43 LED +`<br>`GPA4 -> R2 -> U44 LED +`<br>`GPB3 -> R3 -> U45 LED +` | 왼쪽 TS5 3개의 표시 LED 출력이다. R1~R3는 470 Ω이며 스위치 입력과 LED 출력은 별도 라인이다. INTB는 버튼 입력 변경 알림용이다. |
| MCP23017 U4 / `0x27`, TS5 LED x3 | `I2C1`, `GPIO EXTI` | `PB8 / I2C1_SCL`<br>`PB7 / I2C1_SDA`<br>`INTB -> PF8 / EXTI8`<br>`GPA6 -> R4 -> U46 LED +`<br>`GPA5 -> R5 -> U47 LED +`<br>`GPA4 -> R6 -> U48 LED +` | 오른쪽 TS5 3개의 표시 LED 출력이다. R4~R6는 470 Ω이며 스위치 입력과 LED 출력은 별도 라인이다. INTB는 버튼 입력 변경 알림용이다. |
| 74AHCT1G125 U16 | `TIM16` | `PF6 / TIM16_CH1 -> A / 칩 2번`<br>`Y / 칩 4번 -> R19 330 Ω -> RGB_LED1 DIN`<br>`/OE / 칩 1번 -> GND` | MCU의 RGB 직렬 데이터 신호를 5 V LED 구동 레벨로 변환한다. U16 전원은 5 V이며 출력은 항상 허용된다. |
| XL-5050RGBW-2812B-HM x5 / RGB_LED1~5 | `TIM16`, 74AHCT1G125 | `U16 Y -> R19 -> RGB_LED1 DIN`<br>`RGB_LED1 DOUT -> RGB_LED2 DIN`<br>`RGB_LED2 DOUT -> RGB_LED3 DIN`<br>`RGB_LED3 DOUT -> RGB_LED4 DIN`<br>`RGB_LED4 DOUT -> RGB_LED5 DIN` | 전원은 5 V다. MCP23017 출력과는 연결되지 않는다. BOM 부품명이 SK6812MINI-012와 다르므로 해당 데이터시트만으로 전송 비트 수와 색상 순서를 확정하지 않는다. |

## 5. 저장부

저장부는 트랙 오디오 파일과 설정 파일을 저장하고 읽는 역할을 담당한다.

| 모듈명 | 연결 peripheral | peripheral 연결 pinout | 비고 |
| --- | --- | --- | --- |
| SD 카드 | `SDMMC1`, `GPIO` | `PC8 / SDMMC1_D0`<br>`PC9 / SDMMC1_D1`<br>`PC10 / SDMMC1_D2`<br>`PC11 / SDMMC1_D3`<br>`PC12 / SDMMC1_CK`<br>`PD2 / SDMMC1_CMD`<br>`PD4 / GPIO_Input / SDMMC_Detect` | 4-bit SD bus와 card detect 입력을 사용한다. FatFs 파일 입출력 대상이다. |

## 6. 오디오 입출력부

오디오 입출력부는 XLR부에서 변환한 디지털 오디오 입력과 최종 오디오 출력을 담당한다.

| 모듈명 | 연결 peripheral | peripheral 연결 pinout | 비고 |
| --- | --- | --- | --- |
| PCM1802 오디오 ADC U7 | `SAI1 Block B`, `SAI1 Block A` 공유 클록 | `PE3 / SAI1_SD_B <- DOUT`<br>`PE4 / SAI1_FS_A -> LRCK`<br>`PE5 / SAI1_SCK_A -> BCK`<br>`PG7 / SAI1_MCLK_A -> SCK` | 기존 INMP441 대신 XLR부의 TS472 출력 신호를 디지털 오디오로 변환한다. Block B 수신 데이터와 Block A의 공유 클록 배선이다. `SCK`는 시스템 클록(MCLK)이며 `BCK`와 별도다. `PDW`와 `FSY`는 U7의 `3V3` 패드에 연결되고 `5V`는 캐리어 5 V에 연결된다. 모듈 내부 설정과 실물 동작은 별도 확인한다. |
| PCM5102A I2S DAC U8 | `SAI1 Block A` | `PE4 / SAI1_FS_A -> LCK`<br>`PE5 / SAI1_SCK_A -> BCK`<br>`PE6 / SAI1_SD_A -> DIN`<br>`VCC -> 3.3 V`<br>`XMT -> 3.3 V` | 최종 오디오 출력 DAC다. `XMT`는 캐리어에서 high로 고정되어 있다. U8의 `SCL`은 시스템 클록 표기이며 I2C SCL이 아니다. PG7 MCLK는 U8에 배선되어 있지 않고 `3V3/FLT/DMP/SCL/FMT`에는 캐리어의 별도 신호 배선을 확인하지 못했다. |

## 7. 개발 및 디버그

개발 및 디버그 항목은 제품 동작 요구사항의 직접 구성 요소는 아니지만 펌웨어 다운로드와 디버깅에 필요하다.

| 모듈명 | 연결 peripheral | peripheral 연결 pinout | 비고 |
| --- | --- | --- | --- |
| SWD 디버그 포트 | `DEBUG` | `PA13 / SWDIO`<br>`PA14 / SWCLK` | 펌웨어 다운로드와 디버깅에 사용한다. |

## 8. XLR부

XLR부는 외부 마이크의 XLR 아날로그 입력을 앰프로 증폭한 뒤 외장 오디오 ADC를 통해 SAI 입력으로 전달한다. 신호 경로는 `P1 XLR -> U6 TS472 -> U7 PCM1802 -> PE3 / SAI1_SD_B`이며 MCU의 ADC1에 직접 연결되지 않는다.

| 모듈명 | 연결 peripheral | peripheral 연결 pinout | 비고 |
| --- | --- | --- | --- |
| NC3FAAH-0 XLR 커넥터 P1 | TS472 아날로그 입력 | `P1 1번 -> U6 GND`<br>`P1 2번 -> U6 IN+`<br>`P1 3번 -> U6 IN−` | 각각 실드/접지, 마이크 +, 마이크 − 라인이다. 번호는 PCB 풋프린트와 부품 도면 대조 기준이며 조립 시 실물 단자 표기를 우선 확인한다. |
| TS472 마이크 프리앰프 U6 | PCM1802 아날로그 입력 | `IN+ <- P1 2번`<br>`IN− <- P1 3번`<br>`OUT+ -> U7 아날로그 입력 패드 (82.61350, -46.86300)`<br>`VCC -> 5 V`<br>`GND -> GND` | XLR 입력 신호를 증폭하여 PCM1802로 전달한다. `OUT−` 패드에는 캐리어 배선을 확인하지 못했다. 좌표는 PCB 핀 매핑의 거버 원본 mm 좌표다. |
| PCM1802 오디오 ADC U7 | `SAI1 Block B`, `SAI1 Block A` 공유 클록 | `아날로그 입력 <- U6 OUT+`<br>`DOUT -> PE3 / SAI1_SD_B`<br>`LRCK <- PE4 / SAI1_FS_A`<br>`BCK <- PE5 / SAI1_SCK_A`<br>`SCK <- PG7 / SAI1_MCLK_A` | 아날로그 입력을 SAI 수신 데이터로 변환한다. 연결된 입력의 L/R 채널은 미확정이며 다른 아날로그 입력 패드 `(82.61350, -41.78300)`에는 캐리어 배선을 확인하지 못했다. 전원 및 설정 핀 연결은 오디오 입출력부와 같다. |
