#include "display_task.h"

#include <array>
#include <bitset>
#include <cstdbool>
#include <variant>

#include "cmsis_os2.h"
#include "display_initparams.h"
#include "display_messages.h"
#include "enum_map.hpp"
#include "fx_config.h"
#include "fx_slot.hpp"
#include "gmg12864_lcd.hpp"
#include "mcp23017.hpp"
#include "mcp23017_gpio_id.hpp"
#include "mcp23017_gpio_map.hpp"
#include "menu_icon_encoding.hpp"
#include "page.hpp"
#include "page_navigation_bitset.hpp"
#include "page_slot.hpp"
#include "page_slot_type.hpp"
#include "parameter.hpp"
#include "system_init_event_flag.hpp"
#include "track_config.h"
#include "track_state_id.hpp"
#include "ui_renderer.hpp"
#include "ui_state_id.hpp"
#include "ui_state_label_map.hpp"
#include "utils.hpp"
#include "xl5050_rgbw.hpp"

#define DISPLAY_RENDER_FREQEUNCY_HZ (100UL)
#define DISPLAY_RENDER_DELAY_MS (1000UL / DISPLAY_RENDER_FREQEUNCY_HZ)
#define DISPLAY_RENDER_DELAY_TICKS (pdMS_TO_TICKS(DISPLAY_RENDER_DELAY_MS))

using FxStateArray = std::array<bool, FX_COUNT>;

using FxGpioArray = std::array<Mcp23017::GpioId, FX_COUNT>;

static constexpr FxGpioArray ifx_gpio_ids = {
    Mcp23017::GpioId::LED_IFX_A,
    Mcp23017::GpioId::LED_IFX_B,
    Mcp23017::GpioId::LED_IFX_C,
};

static constexpr FxGpioArray tfx_gpio_ids = {
    Mcp23017::GpioId::LED_TFX_A,
    Mcp23017::GpioId::LED_TFX_B,
    Mcp23017::GpioId::LED_TFX_C,
};

struct MenuSlotSnapshot {

};

struct ParameterSlotSnapshot {

};

using PageSlotSnapshotVariant = std::variant<MenuSlotSnapshot, ParameterSlotSnapshot, std::monostate>;

struct PanelSnapshot {
  char panel_label[DISPLAY_PANEL_LABEL_CAPACITY];
  PageNavigationBitset page_nagivation_bitset;
  PageSlotVariant page_slot_variants[DISPLAY_PAGE_SLOT_COUNT];
};

struct LedSnapshot {
  FxStateArray ifx_states;
  FxStateArray tfx_states;
  TrackStateMachine::TrackIdArray track_ids;
};

static osMessageQueueId_t display_snapshot_mailbox;
static EnumMap<Fx::Slot, bool> ifx_state_snapshot;
static EnumMap<Fx::Slot, bool> tfx_state_snapshot;
static TrackStateMachine::TrackIdArray last_track_ids;
static FxStateArray last_ifx_states;
static FxStateArray last_tfx_states;

static void Run(void);
static void ParseDisplaySnapshot(RtosMessage_DisplaySnapshot& display_snapshot,
                                 PanelSnapshot& panel_snapshot,
                                 LedSnapshot& led_snapshot);
static void ParsePageSlot(RtosPayload_PageSlotRender& rtos_payload_page_slot,
                          PageSlotVariant& page_slot_variant);
static TaskStatus HandlePanelSnapshot(PanelSnapshot& payload);
static TaskStatus HandleLedSnapshot(LedSnapshot& payload);
static TaskStatus RenderFxLed(bool is_on, Mcp23017::GpioId gpio_id);
static void RenderFxLedStateIfChanged(FxStateArray& ifx_states,
                                      FxStateArray& tfx_states);
static void RenderTrackLedStateSnapshotIfChanged(
    TrackStateMachine::TrackIdArray& track_ids);

static int IsValidInitParams(const DisplayInitParams* params) {
  return (params != 0) &&
         (params->display_snapshot_mailbox != 0 && params->hspi != NULL &&
          params->CS_Pin != 0 && params->CS_Port != NULL &&
          params->RST_Pin != 0 && params->RST_Port != NULL &&
          params->DC_Pin != 0 && params->DC_Port != NULL &&
          params->hi2c != NULL && params->i2c1_mutex != 0 &&
          params->system_init_event != 0);
}

void DisplayTask_Init(void* argument) {
  const DisplayInitParams* params = (const DisplayInitParams*)argument;

  if (!IsValidInitParams(params)) {
    // TODO: 초기화 단계에서 오류 발생 시 처리 흐름에 대해 요구사항에서 정의하기
    for (;;) {
      osDelay(1);
    }
  }

  ifx_state_snapshot[Fx::Slot::A] = false;
  ifx_state_snapshot[Fx::Slot::B] = false;
  ifx_state_snapshot[Fx::Slot::C] = false;
  tfx_state_snapshot[Fx::Slot::A] = false;
  tfx_state_snapshot[Fx::Slot::B] = false;
  tfx_state_snapshot[Fx::Slot::C] = false;
  for (std::size_t i = 0; i < TRACK_COUNT; i++) {
    last_track_ids[i] = TrackStateMachine::Id::IDLE;
  }

  display_snapshot_mailbox = params->display_snapshot_mailbox;

  osEventFlagsWait(params->system_init_event, SystemInitEventFlag::Inited,
                   osFlagsWaitAll | osFlagsNoClear, osWaitForever);
  Run();
}

static void Run(void) {
  TickType_t last_wake_ticks = 0, next_wake_ticks;
  RtosMessage_DisplaySnapshot snapshot;
  PanelSnapshot panel_snapshot;
  LedSnapshot led_snapshot;

  for (;;) {
    next_wake_ticks = last_wake_ticks + DISPLAY_RENDER_DELAY_TICKS;
    osDelayUntil(next_wake_ticks);
    last_wake_ticks = osKernelGetTickCount();
    osMessageQueueGet(display_snapshot_mailbox, &snapshot, NULL, 0);
    ParseDisplaySnapshot(snapshot, panel_snapshot, led_snapshot);
    HandlePanelSnapshot(panel_snapshot);
    HandleLedSnapshot(led_snapshot);
  }
}

static void ParseDisplaySnapshot(RtosMessage_DisplaySnapshot& display_snapshot,
                                 PanelSnapshot& panel_snapshot,
                                 LedSnapshot& led_snapshot) {
  panel_snapshot.ui_state_id = Utils::FromRtosEnumValue<UiStateMachine::Id>(
      display_snapshot.panel.rtos_enum_value_ui_state);
  for (std::size_t i = 0; i < DISPLAY_PANEL_LABEL_CAPACITY; i++) {
    panel_snapshot.panel_label[i] = display_snapshot.panel.label[i];
  }
  for (std::size_t i = 0; i < DISPLAY_PAGE_SLOT_COUNT; i++) {
    ParsePageSlot(display_snapshot.panel.page_slots[i],
                  panel_snapshot.page_slots[i]);
  }

  for (std::size_t i = 0; i < FX_COUNT; i++) {
    led_snapshot.ifx_states[i] = display_snapshot.led.ifx_states[i];
    led_snapshot.tfx_states[i] = display_snapshot.led.tfx_states[i];
  }
  for (std::size_t i = 0; i < TRACK_COUNT; i++) {
    led_snapshot.track_ids[i] = Utils::FromRtosEnumValue<TrackStateMachine::Id>(
        display_snapshot.led.rtos_enum_value_track_states[i]);
  }
}

static void ParsePageSlot(RtosPayload_PageSlotRender& rtos_payload_page_slot,
                          PageSlotVariant& page_slot_variant) {
  PageSlotType type = Utils::FromRtosEnumValue<PageSlotType>(
      rtos_payload_page_slot.rtos_enum_value_page_slot_type);
  if (type == PageSlotType::MENU) {
    MenuIconEncoding menu_icon_encoding =
        Utils::FromRtosEnumValue<MenuIconEncoding>(
            rtos_payload_page_slot.data.menu
                .rtos_enum_value16_menu_icon_encoding);

    page_slot_variant = MenuSlot(menu_icon_encoding, UiStateMachine::Id::NONE, );
  } else if (type == PageSlotType::PARAMETER) {
  }
}

static TaskStatus HandlePanelSnapshot(PanelSnapshot& payload) {
  // UiRenderer::DrawPanelLayout(
  //     panel_render_payload.label,
  //     PageNavigationBitset(
  //         panel_render_payload.rtos_enum_value_page_navigation_bitset));

  // for (std::uint8_t i = 0; i < static_cast<std::uint8_t>(SlotIndex::COUNT);
  //      i++) {
  //   const SlotIndex slot_index = static_cast<SlotIndex>(i);
  //   RtosPayload_PageSlotRender* payload =
  //   &panel_render_payload.page_slots[i]; PageSlotType type =
  //   Utils::FromRtosEnumValue<PageSlotType>(
  //       payload->rtos_enum_value_page_slot_type);
  //   if (type == PageSlotType::MENU) {
  //     RtosPayload_MenuRender* menu_render_payload = &payload->data.menu;
  //     MenuIconEncoding icon_encoding =
  //         Utils::FromRtosEnumValue<MenuIconEncoding>(
  //             menu_render_payload->rtos_enum_value16_menu_icon_encoding);
  //     UiRenderer::DrawMenu(icon_encoding, menu_render_payload->label,
  //                          slot_index);
  //   } else if (type == PageSlotType::PARAMETER) {
  //     RtosPayload_ParameterRender* parameter_render_payload =
  //         &payload->data.parameter;
  //     ParameterModel::Parameter parameter{
  //         parameter_render_payload->rtos_parameter_copy};
  //     UiRenderer::DrawParameter(parameter, parameter_render_payload->label,
  //                               slot_index);
  //   }
  // }

  // Gmg12864::Driver::GetInstance().sendBuffer();

  return TASK_STATUS_OK;
}

static TaskStatus HandleLedSnapshot(LedSnapshot& payload) {
  RenderFxLedStateIfChanged(payload.ifx_states, payload.tfx_states);
  RenderTrackLedStateSnapshotIfChanged(payload.track_ids);

  return TASK_STATUS_OK;
}

static void RenderFxLedStateIfChanged(FxStateArray& ifx_states,
                                      FxStateArray& tfx_states) {
  for (std::size_t i = 0; i < ifx_states.size(); i++) {
    if (last_ifx_states[i] != ifx_states[i]) {
      last_ifx_states[i] = ifx_states[i];
      RenderFxLed(ifx_states[i], ifx_gpio_ids[i]);
    }
  }

  for (std::size_t i = 0; i < tfx_states.size(); i++) {
    if (last_tfx_states[i] != tfx_states[i]) {
      last_tfx_states[i] = tfx_states[i];
      RenderFxLed(tfx_states[i], tfx_gpio_ids[i]);
    }
  }
}

// ParameterModel::Id에 매핑된 address, port, 레지스터 상 핀의 비트 위치를
// 찾아야 함 현재 핀 상태에 따라 수정된 핀의 값을 Mcp23017 드라이버에게 넘겨
// 값을 업데이트하라고 함
static TaskStatus RenderFxLed(bool is_on, Mcp23017::GpioId gpio_id) {
  Mcp23017::Driver& driver = Mcp23017::Driver::GetInstance();
  const Mcp23017::PinConfigMap& pin_config_map = Mcp23017::GetPinConfigMap();
  const Mcp23017::PinConfig& pin_config = pin_config_map.Get(gpio_id);
  Mcp23017::LedState pin_state =
      is_on ? Mcp23017::LedState::ON : Mcp23017::LedState::OFF;

  if (driver.UpdateLedState(pin_config.address, gpio_id, pin_state) !=
      Mcp23017::Status::OK) {
    return TASK_STATUS_ERROR;
  }

  return TASK_STATUS_OK;
}

static void RenderTrackLedStateSnapshotIfChanged(
    TrackStateMachine::TrackIdArray& track_ids) {
  Xl5050Rgbw::Driver& driver = Xl5050Rgbw::Driver::GetInstance();
  for (std::size_t i = 0; i < track_ids.size(); i++) {
    if (last_track_ids[i] != track_ids[i]) {
      last_track_ids[i] = track_ids[i];
      driver.UpdateTrackLedStatus(track_ids[i], i);
    }
  }
}
