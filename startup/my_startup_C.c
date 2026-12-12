/*
 * @file      Startup.c
 * @brief     startup code writing by C
 * @date      Tue Aug 25 14:22:12 2026
 * @author    tuan anh
 * @copyright BSD-3-Clause
 *
 * This module
 */
#include <stdint.h>
#define STACK_Start_SP 0x20001000

extern int main(void);
void Rest_Handler(void);

void Default_Handler(void) { Rest_Handler(); }

void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void H_Fault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void MM_Fault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Bus_Fault(void) __attribute__((weak, alias("Default_Handler")));
void Usage_Fault_Handler(void) __attribute__((weak, alias("Default_Handler")));
typedef void (*const pFunc)(void);
pFunc vectors[] __attribute__((section(".vectors"))) = {
    (pFunc)STACK_Start_SP, Rest_Handler, NMI_Handler,         H_Fault_Handler,
    MM_Fault_Handler,      Bus_Fault,    Usage_Fault_Handler,
};
extern unsigned int _S_DATA;
extern unsigned int _E_DATA;
extern unsigned int _S_BSS;
extern unsigned int _E_BSS;
extern unsigned int _E_text;
void Rest_Handler(void) {
    // copy data from rom to ram
    unsigned int DATA_size =
        (unsigned char *)&_E_DATA - (unsigned char *)&_S_DATA;
    unsigned char *P_src = (unsigned char *)&_E_text;
    unsigned char *P_dst = (unsigned char *)&_S_DATA;
    for (int i = 0; i < DATA_size; i++) {
        *((unsigned char *)P_dst++) = *((unsigned char *)P_src++);
    }
    // init the bss with zero
    P_dst = (unsigned char *)&_S_BSS;
    unsigned bss_size = (unsigned char *)&_E_BSS - (unsigned char *)&_S_BSS;
    for (int i = 0; i < bss_size; i++) {
        *((unsigned char *)P_dst++) = (unsigned char)0;
    }
    main();
}
