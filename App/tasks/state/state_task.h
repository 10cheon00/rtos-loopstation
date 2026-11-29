#ifndef STATE_TASK_H
#define STATE_TASK_H

#ifdef __cplusplus
extern "C" {
#endif

#include "button_id.hpp"

void StateTask_LoopQuantizationTimerCallback(void* argument);
void StateTask_Init(void* argument);

#ifdef __cplusplus
}
#endif

#endif
