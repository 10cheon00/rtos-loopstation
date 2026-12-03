---
title: 트랙 간 녹음 및 오버더빙 전이표
version: 0.7.0
change_history:
  - date: 2026-11-29
    version: 0.1.0
    summary: 두 트랙의 현재 상태에 따른 교대 전이와 박자 기준 초기화 및 종료 예약 규칙을 정리함
  - date: 2026-11-29
    version: 0.2.0
    summary: 내 트랙 상태와 입력별 도착 상태를 표로 확장하고 다른 트랙의 재생 상태에 따른 종료 및 예약 만료 규칙을 반영함
  - date: 2026-11-29
    version: 0.2.1
    summary: 박자 경계에 예약하는 녹음 시작과 재생 및 정지 전이를 예약 상태 이름으로 표기함
  - date: 2026-11-29
    version: 0.2.2
    summary: 전이표에서 반복되는 상태와 연속된 동일 결과를 셀 병합으로 정리함
  - date: 2026-11-29
    version: 0.2.3
    summary: 미작성 셀에 하이픈을 표시하고 병합 셀을 가로와 세로 가운데로 정렬함
  - date: 2026-11-29
    version: 0.2.4
    summary: 모든 표의 머리글과 데이터 셀에 얇은 회색 실선 테두리를 적용함
  - date: 2026-12-01
    version: 0.2.5
    summary: 루프 퀀트 예약이 필요한 전이 및 종료 예약 처리 셀을 노란색 배경으로 강조함
  - date: 2026-12-01
    version: 0.3.0
    summary: 초기 상태 열을 추가하고 최초·후속 녹음의 박자 기준과 종료 예약 상태를 명시함
  - date: 2026-12-01
    version: 0.4.0
    summary: 네 예약 상태의 입력 및 만료 행을 추가하고 오버더빙 예약 만료 규칙을 보완함
  - date: 2026-12-01
    version: 0.4.1
    summary: 예약 상태 행과 예약 만료 요약 행에 회색 배경을 적용함
  - date: 2026-12-02
    version: 0.4.2
    summary: 전이 셀의 부가 처리를 약어로 줄이고 예약 만료 이벤트 표기를 통일함
  - date: 2026-12-02
    version: 0.4.3
    summary: 예약 만료 함수명을 보라색 글자로 강조함
  - date: 2026-12-02
    version: 0.4.4
    summary: 녹음 종료 전이 셀의 중복 L.Q. 표기와 약어 설명을 제거함
  - date: 2026-12-02
    version: 0.5.0
    summary: 트랙 간 부가 전이와 예약 상태 입력 규칙을 보완하고 표 설명을 재구성함
  - date: 2026-12-02
    version: 0.5.1
    summary: 아키텍처 폴더로 문서를 이동하고 전이표 개요와 중복 설명을 정리함
  - date: 2026-12-03
    version: 0.6.0
    summary: 실제 전이 맵에 맞춰 도착 상태와 불가능 조건을 수정하고 초기화 입력 행을 추가함
  - date: 2026-12-03
    version: 0.7.0
    summary: 정지 트랙 재생 시작 시 비활성 조건에만 박자 기준을 초기화하도록 명시함
---

# 개요

내 트랙의 현재 상태, 입력 이벤트, 다른 트랙들의 상태를 조건으로 다음 전이 상태를 결정한다.

# 다음 전이 상태 표

<table border="1" style="border-collapse: collapse; border: 1px solid #4a4a4a;">
  <thead>
    <tr>
      <th scope="col" style="border: 1px solid #4a4a4a;">내 트랙 현재 상태</th>
      <th scope="col" style="border: 1px solid #4a4a4a;">입력 이벤트</th>
      <th scope="col" style="border: 1px solid #4a4a4a;">초기 상태<br><code>ALL_IDLE</code></th>
      <th scope="col" style="border: 1px solid #4a4a4a;">활성 트랙 없음<br><code>ALL_IDLE_OR_STOPPED</code></th>
      <th scope="col" style="border: 1px solid #4a4a4a;">다른 트랙 재생중<br><code>OTHER_TRACK_PLAYING</code></th>
      <th scope="col" style="border: 1px solid #4a4a4a;">다른 트랙 최초 녹음중<br> <code>OTHER_TRACK_FIRST_RECORDING</code></th>
      <th scope="col" style="border: 1px solid #4a4a4a;">다른 트랙 녹음중<br><code>OTHER_TRACK_RECORDING</code></th>
      <th scope="col" style="border: 1px solid #4a4a4a;">다른 트랙 오버더빙 중<br><code>OTHER_TRACK_OVERDUBBING</code></th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="3" valign="middle" style="border: 1px solid #4a4a4a;"><code>IDLE</code></th>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RECORD_PLAY</code></th>
      <td valign="middle" style="border: 1px solid #4a4a4a;"><code>RECORDING</code><br><code>*RESET_BEATS</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a;"><code>RECORDING</code><br><code>*RESET_BEATS</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #fff2cc;"><code>RESERVED_RECORDING</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a;"><code>RECORDING</code><br><code>^PLAYING</code><br><code>^*BPM</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #fff2cc;"><code>RESERVED_RECORDING</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #fff2cc;"><code>RESERVED_RECORDING</code><br><code>^PLAYING</code></td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_STOP</code></th>
      <td colspan="6" valign="middle" style="border: 1px solid #4a4a4a;"><code>IDLE</code> </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RESET</code></th>
      <td colspan="6" valign="middle" style="border: 1px solid #4a4a4a;"><code>IDLE</code></td>
    </tr>
  </tbody>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="4" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RESERVED_RECORDING</code></th>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>ENTER_RECORD_PLAY</code></th>
      <td colspan="2" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RESERVED_RECORDING</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td colspan="2" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RESERVED_RECORDING</code></td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>ENTER_STOP</code></th>
      <td colspan="6" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>IDLE</code></td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>ENTER_RESET</code></th>
      <td colspan="6" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>IDLE</code></td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code style="color: #af00db;">HandleLoopQuantizationEvent</code></th>
      <td colspan="6" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RECORDING</code></td>
    </tr>
  </tbody>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="3" valign="middle" style="border: 1px solid #4a4a4a;"><code>RECORDING</code></th>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RECORD_PLAY</code></th>
      <td valign="middle" style="border: 1px solid #4a4a4a;"><code>PLAYING</code> <br><code>*BPM</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #fff2cc;"><code>RESERVED_PLAYING</code></td>
      <td style="border: 1px solid #4a4a4a; background-color: #fff2cc;"><code>RESERVED_PLAYING</code></td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_STOP</code></th>
      <td valign="middle" style="border: 1px solid #4a4a4a;"><code>STOPPED</code> <br><code>*BPM</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #fff2cc;"><code>RESERVED_STOPPING</code></td>
      <td style="border: 1px solid #4a4a4a;"><code>RECORDING</code></td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RESET</code></th>
      <td colspan="6" valign="middle" style="border: 1px solid #4a4a4a;"><code>IDLE</code></td>
    </tr>
  </tbody>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="4" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RESERVED_PLAYING</code></th>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>ENTER_RECORD_PLAY</code></th>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td colspan="2" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RESERVED_PLAYING</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>ENTER_STOP</code></th>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td colspan="2" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RESERVED_STOPPING</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>ENTER_RESET</code></th>
      <td colspan="6" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>IDLE</code></td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code style="color: #af00db;">HandleLoopQuantizationEvent</code></th>
      <td colspan="3" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>PLAYING</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
    </tr>
  </tbody>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="4" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RESERVED_STOPPING</code></th>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>ENTER_RECORD_PLAY</code></th>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td colspan="2" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RESERVED_STOPPING</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>ENTER_STOP</code></th>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td colspan="2" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RESERVED_PLAYING</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>ENTER_RESET</code></th>
      <td colspan="6" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>IDLE</code></td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code style="color: #af00db;">HandleLoopQuantizationEvent</code></th>
      <td colspan="3" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>STOPPED</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
    </tr>
  </tbody>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="3" valign="middle" style="border: 1px solid #4a4a4a;"><code>PLAYING</code></th>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RECORD_PLAY</code></th>
      <td colspan="3" valign="middle" style="border: 1px solid #4a4a4a;"><code>OVERDUBBING</code> </td>
      <td valign="middle" style="border: 1px solid #4a4a4a;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #fff2cc;"><code>RESERVED_OVERDUBBING</code><br><code>^RESERVED_PLAYING</code></td>
      <td style="border: 1px solid #4a4a4a;"><code>OVERDUBBING</code> </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_STOP</code></th>
      <td colspan="3" valign="middle" style="border: 1px solid #4a4a4a;"><code>STOPPED</code> </td>
      <td valign="middle" style="border: 1px solid #4a4a4a;"> - </td>
      <td colspan="2" valign="middle" style="border: 1px solid #4a4a4a;"><code>STOPPED</code> </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RESET</code></th>
      <td colspan="6" valign="middle" style="border: 1px solid #4a4a4a;"><code>IDLE</code></td>
    </tr>
  </tbody>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="4" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RESERVED_OVERDUBBING</code></th>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>ENTER_RECORD_PLAY</code></th>
      <td colspan="4" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RESERVED_OVERDUBBING</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>ENTER_STOP</code></th>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td colspan="2" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>PLAYING</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>PLAYING</code></td>
      <td valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"> - </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>ENTER_RESET</code></th>
      <td colspan="6" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>IDLE</code></td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code style="color: #af00db;">HandleLoopQuantizationEvent</code></th>
      <td colspan="6" valign="middle" style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>OVERDUBBING</code></td>
    </tr>
  </tbody>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="3" valign="middle" style="border: 1px solid #4a4a4a;"><code>STOPPED</code></th>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RECORD_PLAY</code></th>
      <td colspan="2" valign="middle" style="border: 1px solid #4a4a4a;"><code>PLAYING</code><br><code>*RESET_BEATS</code></td>
      <td colspan="4" valign="middle" style="border: 1px solid #4a4a4a;"><code>PLAYING</code> </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_STOP</code></th>
      <td colspan="6" valign="middle" style="border: 1px solid #4a4a4a;"><code>STOPPED</code> </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RESET</code></th>
      <td colspan="6" valign="middle" style="border: 1px solid #4a4a4a;"><code>IDLE</code> </td>
    </tr>
  </tbody>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="3" valign="middle" style="border: 1px solid #4a4a4a;"><code>OVERDUBBING</code></th>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RECORD_PLAY</code></th>
      <td colspan="3" valign="middle" style="border: 1px solid #4a4a4a;"><code>PLAYING</code> </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_STOP</code></th>
      <td colspan="3" valign="middle" style="border: 1px solid #4a4a4a;"><code>STOPPED</code> </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RESET</code></th>
      <td colspan="6" valign="middle" style="border: 1px solid #4a4a4a;"><code>IDLE</code></td>
    </tr>
  </tbody>
</table>

## 표 설명

- 트랙의 모든 상태는 위 전이 표를 따라 전이한다.
- 내 트랙의 현재 상태와 전이 조건에 따라 결정된 다음 상태로 즉시 전이한다.
- 전이 시 추가로 해야하는 작업들은 `*`을 붙여 표시한다. 관련된 항목들은 다음과 같다.
  - `*BPM`: 해당 전이에서 마스터 BPM을 계산한다.
  - `*RESET_BEATS`: 해당 전이에서 `beats_start_ticks`를 현재 틱으로 초기화한다.
- 다른 트랙에 대한 추가 처리는 `^`를 붙여 표시한다.
  - `^(상태)`: 해당 조건의 다른 트랙을 지정한 상태로 전이한다. 예를 들어 `^PLAYING`은 다른 트랙을 `PLAYING`으로 전이한다.
  - `^*BPM`: 다른 트랙의 녹음 길이에 따라 마스터 BPM을 계산한다.
- `IDLE`에서 `ENTER_RECORD_PLAY` 입력 시 다른 트랙이 `PLAYING`이면 내 트랙은 `RESERVED_RECORDING`으로 전이한다.
- 회색 배경은 현재 상태가 `RESERVED_*`인(루프 퀀트가 진행중임을 의미) 행을 나타낸다.
- 노란색 배경은 전이 시 루프 퀀트가 발생함을 나타낸다.
- `RESERVED_*`는 루프 퀀트가 진행중 상태이며, 만료 시 도착 상태는 HandleLoopQuantizationEvent 표를 따른다.
`HandleLoopQuantizationEvent` 행은 RTOS 소프트웨어 타이머가 울렸을 때를 의미하며 진행중인 루프 퀀트가 종료되는 전이가 발생한다.
- `-`는 한 번에 한 트랙만 녹음 또는 오버더빙한다는 규칙에 의해 발생할 수 없는 상황이다.

## `HandleLoopQuantizationEvent`

루프 퀀트가 종료될 때 현재 트랙의 상태에 따라 다음 상태가 결정되며, 아래 표처럼 무조건
한 상태로 전이한다.

<table border="1" style="border-collapse: collapse; border: 1px solid #4a4a4a;">
  <thead>
    <tr>
      <th scope="col" style="border: 1px solid #4a4a4a;">내 트랙 현재 상태</th>
      <th scope="col" style="border: 1px solid #4a4a4a;">전이 후 다음 상태</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RESERVED_RECORDING</code></td>
      <td style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RECORDING</code></td>
    </tr>
    <tr>
      <td style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RESERVED_PLAYING</code></td>
      <td style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>PLAYING</code></td>
    </tr>
    <tr>
      <td style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RESERVED_STOPPING</code></td>
      <td style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>STOPPED</code></td>
    </tr>
    <tr>
      <td style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>RESERVED_OVERDUBBING</code></td>
      <td style="border: 1px solid #4a4a4a; background-color: #eeeeee;"><code>OVERDUBBING</code></td>
    </tr>
  </tbody>
</table>
