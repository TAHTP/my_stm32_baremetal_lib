#ifndef STM32F103_CAN_DRIVER_H_
#define STM32F103_CAN_DRIVER_H_
#include "stm32f103xx.h"
#include <stdint.h >

typedef struct {
    uint8_t BaudRate;
} Bit_Timming_Config;
typedef struct {
    uint32_t ID;
    uint32_t ID_Type;
} Transmit_Handling;
typedef struct {
    Bit_Timming_Config *Bit_timming;
    Transmit_Handling *Transmit_Handling;
    uint8_t Data_Length;
    uint32_t Data_Information_high;
    uint32_t Data_Information_low;
} bxCAN_Config_t;
#define Standard_ID 0
#define Extended_ID 1
void MCAL_CAN_Init(bxCAN_Config_t *CANx, bxCAN1_Typedef_t *CAN_config);
void MCAL_CAN_Deinit();
void MCAL_CAN_Transmit(bxCAN_Config_t *CANx, bxCAN1_Typedef_t *CAN_config);

#endif /* STM32F103_CAN_DRIVER_H_* /
