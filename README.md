# STM32F103C8T6 Bare-metal Driver Library

Thư viện driver mức thanh ghi (register-level) cho STM32F103C8T6 (ARM Cortex-M3), viết từ con trỏ thanh ghi, kèm Startup code, Linker script và Makefile — không phụ thuộc IDE.

## Cấu trúc

```
inc/        # Header: base address, NVIC, peripheral structs, driver API
src/        # Driver source: GPIO, RCC, EXTI, USART, SysTick, CAN + main.c mẫu
startup/    # Vector table + Reset Handler (assembly)
linker/     # Linker script (Flash 64KB / RAM 20KB)
Makefile    # Build bằng GNU Arm toolchain
```

## Driver có sẵn

- GPIO, RCC, EXTI, USART, SysTick, CAN

## Cách build

```bash
make
make size
make clean
```

## Cách nạp

```bash
make flash   # cần OpenOCD + ST-Link
```

## Link hồ sơ

Dự án trong hồ sơ năng lực: *Xây dựng thư viện ngoại vi & Quy trình build Bare-metal cho STM32F103*.

Repo: https://github.com/TAHTP/my_stm32_baremetal_lib
