---
title: RTOS Loop Station 프로젝트 소개
version: 0.8.0
change_history:
  - date: 2026-07-02
    version: 0.1.0
    summary: docs 문서 묶음의 README를 생성하고 주요 기획 문서 목록을 정리함
  - date: 2026-07-04
    version: 0.2.0
    summary: FX 설계 문서와 계층 분리 설계 문서를 문서 목록에 추가함
  - date: 2026-07-07
    version: 0.3.0
    summary: 오디오 데이터 포맷 문서를 문서 목록에 추가함
  - date: 2026-07-07
    version: 0.4.0
    summary: docs 하위 폴더 구조와 각 폴더의 목적을 명시함
  - date: 2026-07-07
    version: 0.4.1
    summary: docs 폴더 재구성에 따라 문서 링크를 갱신함
  - date: 2026-07-08
    version: 0.5.0
    summary: 태스크 메시지 설계 문서를 문서 목록에 추가함
  - date: 2026-07-10
    version: 0.6.0
    summary: TODO 목록 자동 생성 뷰와 메시지 기반 아키텍처 문서 링크를 문서 목록에 추가함
  - date: 2026-07-11
    version: 0.7.0
    summary: V 모델 문서 폴더 구조와 아키텍처 및 기능 문서 파일명 규칙을 추가함
  - date: 2026-07-11
    version: 0.7.1
    summary: 이전 폴더 구조 기준 문서 목록을 제거하고 작성 원칙을 현재 문서 구조에 맞게 정리함
  - date: 2026-12-02
    version: 0.8.0
    summary: README를 루트로 이동하고 루트 및 App 직속 폴더 소개로 재구성함
---

# RTOS Loop Station

## 루트 폴더

- [`.agents/`](.agents/): 프로젝트에서 사용하는 Codex 스킬.
- [`.codex/`](.codex/): 프로젝트의 Codex 설정.
- [`.settings/`](.settings/): STM32 개발 환경의 프로젝트 설정.
- [`App/`](App/): 루프 스테이션의 애플리케이션 코드.
- [`Core/`](Core/): CubeMX에 의해 자동 생성된 폴더.
- [`Drivers/`](Drivers/): CubeMX에 의해 자동 생성된 폴더.
- [`FATFS/`](FATFS/): CubeMX에 의해 자동 생성된 폴더.
- [`Middlewares/`](Middlewares/): CubeMX에 의해 자동 생성된 폴더.
- [`ThirdParty/`](ThirdParty/): SEGGER SystemView와 RTT 등 외부 라이브러리.
- [`cmake/`](cmake/): 빌드 도구체인과 CMake 설정. `stm32cubemx/`는 CubeMX에 의해 자동 생성된 폴더.
- [`dev-log/`](dev-log/): 날짜별 개발 일지.
- [`docs/`](docs/): 하드웨어 자료, 요구사항, 설계, 기능 명세 및 TODO 목록.
- [`pcb/`](pcb/): PCB 제작 자료, 부품 목록, 배치 정보 및 데이터시트.
- [`scripts/`](scripts/): 개발 작업에 사용하는 실행 스크립트.
- [`tools/`](tools/): SystemView 연결 도구와 프로젝트 관리 보조 도구.

## App/ 직속 폴더

- [`drivers/`](App/drivers/): 디스플레이, GPIO 확장기, LED 등 외부 장치 드라이버.
- [`libraries/`](App/libraries/): u8g2 등 애플리케이션에서 사용하는 외부 라이브러리.
- [`messages/`](App/messages/): RTOS 태스크 사이에 전달하는 메시지와 데이터 구조.
- [`stores/`](App/stores/): 시스템 및 FX 파라미터 저장소.
- [`tasks/`](App/tasks/): 오디오, 입력, 디스플레이, 상태 관리 및 시스템 초기화 태스크.
- [`types/`](App/types/): 입력 장치 식별자, 파라미터 등 공용 타입.
- [`utils/`](App/utils/): 열거형 맵, 뮤텍스 보호 등 공용 유틸리티.
