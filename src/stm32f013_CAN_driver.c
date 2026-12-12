#include "stm32f103_Can_driver.h"
#include "stm32f103_RCC_driver.h"
#include "stm32f103xx.h"
#include <stdint.h>

void MCAL_CAN_Init(bxCAN_Config_t *CANx, bxCAN1_Typedef_t *CAN_config) {
    uint8_t tq = 1 / (CANx->Bit_timming->BaudRate * 17);
    uint32_t tq_MUL_BRP = tq * 36000000;
    CAN_config->BTR &= ~(0xFFFF << 0);
    CAN_config->BTR |=
        ((tq_MUL_BRP - 1) << 0) | (14 << 16) | (1 << 20) | (1 << 24);
    CAN_config->MCR |= 1 << 0;
    while (!(CAN_config->MSR & (1 << 0)))
        ;
    while ((CAN_config->MSR & (1 << 0))) {
    }
}

void MCAL_CAN_Deinit() {
    RCC->APB1RSTR |= 1 << 25;
    RCC->APB1RSTR &= ~(1 << 25);
}

void MCAL_CAN_Transmit(bxCAN_Config_t *CANx, bxCAN1_Typedef_t *CAN_config) {
    uint32_t code = (CANx->TSR & (0x03 << 24));
    uint32_t data_length = CANx->Data_Length;
    switch (code) {
    case 0: {
        if (CANx->Transmit_Handling->ID_Type == Extended_ID) {
            CAN_config->TI0R |= (1 << 2);
        }
        CAN_config->TDT0R |= (data_length << 0);
        CAN_config->TDL0R = CANx->Data_Information_high;
        CAN_config->TDH0R = CANx->Data_Information_low;
        while ((CANx->TSR & (1 << 26)))
            ;
        if ((CANx->TSR & (1 << 0))) {
            CANx->TSR |= (1 << 0);
        } else {
        }
        break;
    }
    case 1: {
        if (CANx->Transmit_Handling->ID_Type == Extended_ID) {
            CAN_config->TI1R |= (1 << 2);
        }
        CAN_config->TDT1R |= (data_length << 0);
        CAN_config->TDL1R = CANx->Data_Information_high;
        CAN_config->TDH1R = CANx->Data_Information_low;
        while ((CANx->TSR & (1 << 26)))
            ;
        if ((CANx->TSR & (1 << 0))) {
            CANx->TSR |= (1 << 0);
        } else {
        }
        break;
    }
    case 2: {
        if (CANx->Transmit_Handling->ID_Type == Extended_ID) {
            CAN_config->TI2R |= (1 << 2);
        }
        CAN_config->TDT2R |= (data_length << 0);
        CAN_config->TDL2R = CANx->Data_Information_high;
        CAN_config->TDH2R = CANx->Data_Information_low;
        while ((CANx->TSR & (1 << 26)))
            ;
        if ((CANx->TSR & (1 << 0))) {
            CANx->TSR |= (1 << 0);
        } else {
        }
        break;
    }
    case 3: {
        break;
    }
    default:
        break;
    }
}
