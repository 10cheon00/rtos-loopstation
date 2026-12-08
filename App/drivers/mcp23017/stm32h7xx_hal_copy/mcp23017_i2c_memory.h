#ifndef MCP23017_I2C_MEMORY_H
#define MCP23017_I2C_MEMORY_H

#include "stm32h7xx_hal_i2c.h"

#ifdef __cplusplus
extern "C" {
#endif

HAL_StatusTypeDef HAL_Modified_I2C_Mem_Write(I2C_HandleTypeDef* hi2c,
                                            uint16_t device_address, uint16_t reg,
                                            uint16_t register_address_size, uint8_t* data,
                                            uint16_t size, uint32_t timeout);
HAL_StatusTypeDef HAL_Modified_I2C_Mem_Read(I2C_HandleTypeDef* hi2c,
                                           uint16_t device_address, uint16_t reg,
                                           uint16_t register_address_size, uint8_t* data,
                                           uint16_t size, uint32_t timeout);

#ifdef __cplusplus
}
#endif

#endif
