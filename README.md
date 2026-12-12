# STM32F103C8T6 Bare-metal Driver Library

Thư viện driver mức thanh ghi (register-level) cho STM32F103C8T6 (ARM Cortex-M3), viết từ con trỏ thanh ghi, kèm Startup code, Linker script và Makefile — không phụ thuộc IDE.

## Cấu trúc

```
inc/        # Header: base address, NVIC, peripheral structs, driver API (GPIO, RCC, EXTI, USART, SysTick, CAN)
src/        # Driver source: GPIO, RCC, EXTI, USART, SysTick, CAN + main.c mẫu (blink LED PC13)
startup/    # Startup code (2 bản của riêng tôi)
linker/     # Linker script (Flash 64KB / RAM 20KB)
Makefile    # Build bằng GNU Arm toolchain
```

## Startup code (folder `startup/`)

Có 2 bản startup do tôi tự viết:

| File | Ngôn ngữ | Mô tả |
|------|----------|-------|
| `my_startup_C.c` | C | Khởi tạo stack, vector table, sao chép `.data` từ Flash sang RAM, xóa `.bss`, rồi nhảy vào `main()` |
| `my_startup_assembly.s` | Assembly | Vector table + Reset Handler bằng assembly Cortex-M3 |

Mỗi file có thể dùng độc lập làm điểm vào (entry point) của firmware. Chỉ nên chọn **một trong hai** khi build.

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
