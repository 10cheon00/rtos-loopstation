#ifndef STATE_INITPARAMS_H
#define STATE_INITPARAMS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "cmsis_os2.h"
#include "queue.h"
#include "stm32h7xx_hal.h"

typedef struct {
  osMessageQueueId_t state_event_queue;
  QueueHandle_t display_snapshot_mailbox;
  QueueHandle_t audio_event_snapshot_mailbox;
  osTimerId_t loop_quantization_timer;
  I2C_HandleTypeDef* hi2c;
  osMutexId_t i2c_mutex;
  osEventFlagsId_t system_init_event;
} StateInitParams;

#ifdef __cplusplus
}
#endif

#endif
