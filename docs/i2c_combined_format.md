# I2C 프로토콜 기본

## 이론

하나 또는 여러개의 마스터가 여러 슬레이브와 통신이 가능하다. 통신은 SCL, SDA라인을 통해 이뤄지며 여러 슬레이브, 마스터와 한 버스를 공유하기 때문에 `Half-duplex`다. 

마스터 입장에서는 슬레이브들을 구분할 수 있어야 하므로 슬레이브마다 주소값이 부여되며, 각 주소값은 고유해야한다. 

주소값 범위는 7비트(`0x00`~`0x7F`)로 지정되어 있고 예약된 주소들이 있으므로 실제 사용 가능한 주소값 범위는 `0x08`~`0x77`이다.

## 통신 절차

1. 마스터는 계속 SCL라인으로 클럭을 만든다. 이 클럭이 `HIGH` -> `LOW`로 갈 때 값 전송 시작, `LOW` -> `HIGH`로 갈 때 값 전송 종료를 의미한다.
2. 마스터는 클럭에 따라 값을 SDA라인에 적는다. SDA가 `HIGH`면 1, `LOW`면 0이다.
3. 마스터가 통신 시작을 선언한다. SDA, SCL이 모두 `HIGH`상태일 때 SDA를 `LOW`로 바꾸어 통신이 시작됨을 알린다.
4. 슬레이브는 이 신호를 감지하고 그 다음에 오는 주소값을 확인하게 되는데, 마스터는 주소값 7비트 + 명령 1비트(Read = `1`, Write = `0`) 총 8비트를 MSB부터 보낸다.
5. 8비트 전송이 끝나면 마스터는 SDA라인 제어를 그만 두고, 마스터가 보낸 주소값에 해당하는 모듈이 SDA라인을 제어하기 시작한다. 
6. 9비트 클럭에 슬레이브가 ACK 신호를 보낸다. `0`이면 ACK, `1`이면 NACK이다.
7. 이제 마스터가 데이터를 보낸다. 데이터를 보내는 형식 같은 방식인데, 마스터가 8비트 데이터를 보내면 슬레이브가 1비트 응답으로 답하는 형태다. 

# 이 프로젝트에서 사용하는 I2C 프로토콜

이 프로젝트에서는 Mcp23017 모듈을 제어할 때 모듈 내에 있는 레지스터를 읽거나 수정한다. 따라서 단순 Send/Receive 하는 API 대신 [HAL_I2C_Mem_Read](https://github.com/10cheon00/rtos-loopstation/blob/4fbd60b5b3fb647987b0416648a396b3d17afe85/Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_i2c.c#L2660), [HAL_I2C_Mem_Write](https://github.com/10cheon00/rtos-loopstation/blob/4fbd60b5b3fb647987b0416648a396b3d17afe85/Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_i2c.c#L2523)와 같은 함수를 사용한다.

## `HAL_I2C_Mem_Read`

함수 주석을 읽어보면, 일정 크기의 데이터를 블로킹 방식으로 슬레이브의 메모리에서 읽어온다고 되어 있다. 인자로는 i2c 핸들, i2c에서 슬레이브의 주소, 슬레이브 속 메모리 주소(`uint16_t`), 읽어올 데이터 크기, 값을 저장할 버퍼, 버퍼 크기, 타임아웃 시간이 있다. 

### NXP Combined Format

이 함수의 실행 흐름을 설명하려면 I2C를 제안한 회사(NXP)가 사용했던 관례를 이해하는 것이 도움이 된다.

> [https://www.nxp.com/docs/en/user-guide/UM10204.pdf](https://www.nxp.com/docs/en/user-guide/UM10204.pdf)
>
> 이 문서의 3.1.10 문단에 설명이 적혀있다.

- 쓰기 절차
  1. 우선 슬레이브에 메모리를 쓰려면 R/W 비트를 `0`으로 설정하고 슬레이브 주소를 전송한다.
  2. 슬레이브는 주소값을 읽어 자신에게 향하는 메세지임을 알게 되고 쓰기 명령을 보냈음을 알고 ACK 비트를 전송한다.
  3. 마스터가 ACK 신호를 받으면 데이터를 전송한다. 단, 처음에는 슬레이브 내부 메모리의 주소값을 전송해야한다. 첫 데이터 전송 이후에는 메모리에 쓸 데이터를 전송한다.
  <img width="609" height="219" alt="image" src="https://github.com/user-attachments/assets/7970e72f-ff7c-4886-9f34-887c5afb9b2d" />

- 읽기 절차
  1. 슬레이브 내부 메모리를 읽기 위해 R/W 비트를 `0`로 설정하고 슬레이브 주소를 전송한다.
     > 일단 어떤 메모리를 읽을건지 알려야 하므로 쓰기 모드로 전송한다.
  2. 슬레이브는 주소값을 읽어 자신에게 향하는 메세지임을 알게 되고 쓰기 명령을 보냈음을 알고 ACK 비트를 전송한다.
  3. 마스터가 ACK 신호를 받으면 데이터를 전송한다. 단, **이번에는 슬레이브 내부 메모리의 주소값만 전송한다.**
  4. 슬레이브가 ACK 신호를 보내면 읽을 메모리 주소 쓰기가 끝난 것이므로 읽기 명령을 전송해야한다... 
     이 때 통신을 끝내면 다른 마스터가 기회를 얻을 수도 있으므로 전송을 재시작한다. SCL를 `HIGH`로 유지하면서 SDA을 `LOW`로 만든다. 
  5. R/W비트를 = `1`로 설정하고 슬레이브 주소를 전송하면 슬레이브는 ACK 신호로 응답하고, 내부 메모리에 담긴 데이터를 보내온다.
  <img width="609" height="197" alt="image" src="https://github.com/user-attachments/assets/777a2fe8-a2af-4a20-be53-a671b2bd6f72" />

---

`HAL_I2C_Mem_Read`, `HAL_I2C_Mem_Write` 함수에서는 위 과정이 그대로 나타난다.

아래 코드는 슬레이브 주소와 메모리 주소를 전송한다.

https://github.com/10cheon00/rtos-loopstation/blob/59adc219a94c2bc9069453b0688f226ea4b4efd4/Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_i2c.c#L2697

그 뒤에 이어지는 코드는 다시 슬레이브 주소를 전송하되 `I2C_RELOAD_MODE`를 사용하고, `I2C_GENERATE_START_READ`를 사용하여 슬레이브가 보내는 메모리 데이터를 받기 위해 준비한다.

https://github.com/10cheon00/rtos-loopstation/blob/59adc219a94c2bc9069453b0688f226ea4b4efd4/Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_i2c.c#L2704-L2719

> `if-else`로 감싸져 있는데 대용량 전송에 대한 처리를 위함이다.

아래 코드는 `do-whlie`을 사용하여 슬레이브가 보내오는 데이터를 반복적으로 수신하고 종료하는 코드다.

https://github.com/10cheon00/rtos-loopstation/blob/59adc219a94c2bc9069453b0688f226ea4b4efd4/Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_i2c.c#L2719-L2757

