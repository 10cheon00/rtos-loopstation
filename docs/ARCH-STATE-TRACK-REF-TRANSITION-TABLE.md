---
title: 트랙 간 녹음 및 오버더빙 전이표
version: 0.2.4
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
---

# 트랙 간 녹음 및 오버더빙 전이표

내 트랙의 현재 상태와 입력 이벤트로 행을 선택한다. 다른 트랙 중 `RECORDING` 또는 `OVERDUBBING` 상태인 트랙이 있으면 해당 열을 사용한다. 그 외에는 `PLAYING` 상태인 다른 트랙이 있는지에 따라 열을 선택한다. `활성 트랙 없음`은 다른 트랙 중 이 세 상태에 해당하는 트랙이 없는 경우다.

## 내 트랙의 도착 상태

<table border="1" style="border-collapse: collapse; border: 1px solid #4a4a4a;">
  <thead>
    <tr>
      <th scope="col" style="border: 1px solid #4a4a4a;">내 트랙 현재 상태</th>
      <th scope="col" style="border: 1px solid #4a4a4a;">입력 이벤트</th>
      <th scope="col" style="border: 1px solid #4a4a4a;">활성 트랙 없음</th>
      <th scope="col" style="border: 1px solid #4a4a4a;">다른 트랙 <code>PLAYING</code></th>
      <th scope="col" style="border: 1px solid #4a4a4a;">다른 트랙 <code>RECORDING</code> 최초 녹음</th>
      <th scope="col" style="border: 1px solid #4a4a4a;">다른 트랙 <code>RECORDING</code> 후속 녹음</th>
      <th scope="col" style="border: 1px solid #4a4a4a;">다른 트랙 <code>OVERDUBBING</code></th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="2" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>IDLE</code></th>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RECORD_PLAY</code></th>
      <td colspan="3" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>RECORDING</code> 즉시</td>
      <td colspan="2" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>RESERVED_RECORDING</code></td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_STOP</code></th>
      <td colspan="5" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>IDLE</code> 유지</td>
    </tr>
  </tbody>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="2" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>RECORDING</code></th>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RECORD_PLAY</code></th>
      <td style="border: 1px solid #4a4a4a;"><code>PLAYING</code> 종료 규칙 적용</td>
      <td style="border: 1px solid #4a4a4a;"><code>RESERVED_PLAYING</code></td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_STOP</code></th>
      <td style="border: 1px solid #4a4a4a;"><code>STOPPED</code> 종료 규칙 적용</td>
      <td style="border: 1px solid #4a4a4a;"><code>RESERVED_STOPPING</code></td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
    </tr>
  </tbody>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="2" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>PLAYING</code></th>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RECORD_PLAY</code></th>
      <td colspan="2" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>OVERDUBBING</code> 즉시</td>
      <td colspan="2" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>OVERDUBBING</code> 박자 경계</td>
      <td style="border: 1px solid #4a4a4a;"><code>OVERDUBBING</code> 즉시</td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_STOP</code></th>
      <td colspan="5" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>STOPPED</code> 즉시</td>
    </tr>
  </tbody>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="3" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>STOPPED</code></th>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RECORD_PLAY</code></th>
      <td colspan="5" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>PLAYING</code> 즉시</td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_STOP</code></th>
      <td colspan="5" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>STOPPED</code> 유지</td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RESET</code></th>
      <td colspan="5" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>IDLE</code> 즉시</td>
    </tr>
  </tbody>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="2" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>OVERDUBBING</code></th>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_RECORD_PLAY</code></th>
      <td colspan="2" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>PLAYING</code> 즉시</td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>ENTER_STOP</code></th>
      <td colspan="2" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>STOPPED</code> 즉시</td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;"> - </td>
    </tr>
  </tbody>
</table>

`RESERVED_*`는 루프 퀀트 예약 시 진입하는 상태이며, 만료 시 도착 상태는 아래 예약 만료 표를 따른다. `박자 경계`는 해당 경계에서 적용하는 전이를 뜻한다. `-`는 도착 상태가 정해지지 않았거나 한 번에 한 트랙만 녹음 또는 오버더빙한다는 규칙에서 성립하지 않는 조합이다.

## 교대 시 다른 트랙의 도착 상태

교대는 내 트랙에서 `IDLE → RECORDING` 또는 `PLAYING → OVERDUBBING`을 요청할 때 발생한다. 같은 박자에 두 전이가 예약되면 상태 관리 태스크는 한 만료 이벤트에서 다른 트랙을 먼저 종료하고 내 트랙을 시작한다. 즉시 교대에서도 같은 순서를 따른다.

<table border="1" style="border-collapse: collapse; border: 1px solid #4a4a4a;">
  <thead>
    <tr>
      <th scope="col" style="border: 1px solid #4a4a4a;">내 트랙 현재 상태</th>
      <th scope="col" style="border: 1px solid #4a4a4a;">내 트랙 최종 상태</th>
      <th scope="col" style="border: 1px solid #4a4a4a;">다른 트랙 현재 상태</th>
      <th scope="col" style="border: 1px solid #4a4a4a;">다른 트랙 도착 상태</th>
      <th scope="col" style="border: 1px solid #4a4a4a;">다른 트랙 전이 시점</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="3" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>IDLE</code></th>
      <td rowspan="3" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>RECORDING</code></td>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>RECORDING</code> 최초 녹음</th>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;">즉시 종료</td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>RECORDING</code> 후속 녹음</th>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;">박자 경계에서 종료</td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>OVERDUBBING</code></th>
      <td style="border: 1px solid #4a4a4a;"><code>PLAYING</code></td>
      <td style="border: 1px solid #4a4a4a;">즉시</td>
    </tr>
  </tbody>
  <tbody>
    <tr>
      <th scope="rowgroup" rowspan="2" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>PLAYING</code></th>
      <td rowspan="2" align="center" valign="middle" style="border: 1px solid #4a4a4a;"><code>OVERDUBBING</code></td>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>RECORDING</code></th>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;">박자 경계에서 종료</td>
    </tr>
    <tr>
      <th scope="row" style="border: 1px solid #4a4a4a;"><code>OVERDUBBING</code></th>
      <td style="border: 1px solid #4a4a4a;"> - </td>
      <td style="border: 1px solid #4a4a4a;">즉시 종료</td>
    </tr>
  </tbody>
</table>

## 박자 기준과 녹음 종료

<table border="1" style="border-collapse: collapse; border: 1px solid #4a4a4a;">
  <thead>
    <tr>
      <th scope="col" style="border: 1px solid #4a4a4a;">조건</th>
      <th scope="col" style="border: 1px solid #4a4a4a;">처리</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td style="border: 1px solid #4a4a4a;">녹음된 트랙이 있고 재생 중인 트랙이 없는 상태에서 새 녹음 시작</td>
      <td style="border: 1px solid #4a4a4a;"><code>last_beat_ticks</code>를 현재 틱으로 초기화한다.</td>
    </tr>
    <tr>
      <td style="border: 1px solid #4a4a4a;">위 조건에서 시작한 녹음의 종료 요청</td>
      <td style="border: 1px solid #4a4a4a;">박자 경계에 종료를 예약한다.</td>
    </tr>
    <tr>
      <td style="border: 1px solid #4a4a4a;">최초 녹음 종료</td>
      <td style="border: 1px solid #4a4a4a;">마스터 BPM을 계산한다.</td>
    </tr>
    <tr>
      <td style="border: 1px solid #4a4a4a;">내 녹음 종료 요청이 위 종료 예약 조건에 해당하지 않고 재생 중인 다른 트랙도 없음</td>
      <td style="border: 1px solid #4a4a4a;">내 트랙을 표의 도착 상태로 즉시 전이한다.</td>
    </tr>
  </tbody>
</table>

## 루프 퀀트 예약 만료

<table border="1" style="border-collapse: collapse; border: 1px solid #4a4a4a;">
  <thead>
    <tr>
      <th scope="col" style="border: 1px solid #4a4a4a;">내 트랙 현재 상태</th>
      <th scope="col" style="border: 1px solid #4a4a4a;">유효한 예약의 만료 시 도착 상태</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td style="border: 1px solid #4a4a4a;"><code>RESERVED_RECORDING</code></td>
      <td style="border: 1px solid #4a4a4a;"><code>RECORDING</code></td>
    </tr>
    <tr>
      <td style="border: 1px solid #4a4a4a;"><code>RESERVED_PLAYING</code></td>
      <td style="border: 1px solid #4a4a4a;"><code>PLAYING</code></td>
    </tr>
    <tr>
      <td style="border: 1px solid #4a4a4a;"><code>RESERVED_STOPPING</code></td>
      <td style="border: 1px solid #4a4a4a;"><code>STOPPED</code></td>
    </tr>
  </tbody>
</table>
