#ifndef DISPLAY_MESSAGES_H
#define DISPLAY_MESSAGES_H

#include <stdint.h>

#include "FreeRTOS.h"
#include "rtos_enum_value.h"
#include "rtos_parameter_copy.h"
#include "track_config.h"
#include "fx_config.h"

#define DISPLAY_COMMAND_QUEUE_TIMEOUT_500MS (500UL)
#define DISPLAY_PANEL_LABEL_CAPACITY ((size_t) 16U)
#define DISPLAY_PAGE_SLOT_COUNT ((size_t)4U)

typedef struct {
  RtosParameterCopy rtos_parameter_copy;
  const char* label;
} RtosPayload_ParameterRender;

typedef struct {
  RtosEnumValue16 rtos_enum_value16_menu_icon_encoding;
  const char* label;
} RtosPayload_MenuRender;

typedef struct {
  RtosEnumValue rtos_enum_value_page_slot_type;
  union {
    RtosPayload_MenuRender menu;
    RtosPayload_ParameterRender parameter;
  } data;
} RtosPayload_PageSlotRender;

typedef struct {
  char label[DISPLAY_PANEL_LABEL_CAPACITY];
  RtosEnumValue rtos_enum_value_page_navigation_bitset;
  RtosPayload_PageSlotRender page_slots[DISPLAY_PAGE_SLOT_COUNT];
} RtosPayload_SlotPanel;

typedef struct {
  float bpm;
} RtosPayload_HomePanel;

typedef struct {
  RtosEnumValue rtos_enum_panel_type;
  union {
    RtosPayload_SlotPanel slot;
    RtosPayload_HomePanel home;
  } data;
} RtosPayload_PanelRender;

typedef struct {
  bool ifx_states[FX_COUNT];
  bool tfx_states[FX_COUNT];
  RtosEnumValue rtos_enum_value_track_states[TRACK_COUNT];
} RtosPayload_LedRender;

typedef struct {
  RtosPayload_PanelRender panel;
  RtosPayload_LedRender led;
} RtosMessage_DisplaySnapshot;

#endif
