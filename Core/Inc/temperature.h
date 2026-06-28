#ifndef INC_TEMPERATURE_H_
#define INC_TEMPERATURE_H_

#include "stm32l4xx_hal.h"

// Factory calibration addresses for STM32L452
#define TS_CAL1_ADDR ((uint16_t*) ((uint32_t) 0x1FFF75A8)) // 30 °C
#define TS_CAL2_ADDR ((uint16_t*) ((uint32_t) 0x1FFF75CA)) // 130 °C

// Function Prototypes
void Temperature_Init(void);
int32_t Temperature_Read(void);

#endif /* INC_TEMPERATURE_H_ */
