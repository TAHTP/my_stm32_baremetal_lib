# STM32F103C8T6 Bare-metal Peripheral Drivers

Thư viện_driver mức thanh ghi (register-level) cho vi điều khiển **STM32F103C8T6** (ARM Cortex-M3), viết hoàn toàn từ con trỏ thanh ghi, kèm **Startup code, Linker script và Makefile** — không phụ thuộc IDE (Không dùng STM32CubeMX, không dùng Keil/STM32CubeIDE).

Đây là bằng chứng cho dự án: *"Xây dựng thư viện ngoại vi & Quy trình build Bare-metal cho STM32F103"* trong hồ sơ năng lực.

## Cấu trúc thư mục

```
stm32f103-baremetal/
├── inc/                 # Header layer: base address, NVIC, peripheral structs, driver APIs
│   ├── stm32f103xx.h           # Register layer & base addresses (RM0008)
│   ├── stm32f103_gpio_driver.h
│   ├── stm32f103_RCC_driver.h
│   ├── stm32f103_EXTI_driver.h
│   ├── stm32f103_USART_driver.h
│   ├── stm32f103_systick_driver.h
│   └── stm32f103_Can_driver.h
├── src/                 # Driver implementations (.c)
│   ├── main.c             # Ví dụ blink LED PC13
│   ├── stm32f103_gpio_driver.c
│   ├── stm32f103_RCC_driver.c
│   ├── stm32f103_EXTI_driver.c
│   ├── stm32f103_USART_driver.c
│   └── stm32f103_systick_driver.c
├── startup/             # Vector table + Reset Handler (Assembly)
│   └── startup_stm32f103.s
├── linker/              # Linker script (Flash 64KB / RAM 20KB)
│   └── stm32f103.ld
├── Makefile             # Quy trình build GNU Arm Embedded Toolchain
├── .gitignore
└── README.md
```

## Driver đã triển khai

| Ngoại vi | File header | File nguồn | Chức năng chính |
|----------|-------------|------------|-----------------|
| GPIO | `stm32f103_gpio_driver.h` | `stm32f103_gpio_driver.c` | Cấu hình MODE/CNF, ghi/đọc chân |
| RCC | `stm32f103_RCC_driver.h` | `stm32f103_RCC_driver.c` | Bật/tắt xung nhịp périphérik |
| EXTI | `stm32f103_EXTI_driver.h` | `stm32f103_EXTI_driver.c` | Ngắt ngoài |
| USART | `stm32f103_USART_driver.h` | `stm32f103_USART_driver.c` | Giao tiếp UART |
| SysTick | `stm32f103_systick_driver.h` | `stm32f103_systick_driver.c` | Bộ đếm thời gian hệ thống |
| CAN | `stm32f103_Can_driver.h` | `stm32f013_CAN_driver.c` | Controller Area Network |

> Lưu ý: file `stm32f013_CAN_driver.c` có tên còn chứa `f013` do legacy từ bản thảo đầu, nhưng nội dung triển khai cho STM32F103. Có thể đổi tên sang `stm32f103_CAN_driver.c` khi làm sạch thêm.

## Yêu cầu hệ thống

- [GNU Arm Embedded Toolchain](https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain/gnu-rm/downloads) (`arm-none-eabi-gcc`, `arm-none-eabi-objcopy`, …)
- `make`

## Cách build

```bash
make
```

Sản phẩm xuất ra tại `build/`:
- `firmware.elf` — file debug
- `firmware.hex` — nạp qua ST-Link/J-Link
- `firmware.bin` — nạp nhịp thô

Xem kích thước flash/RAM:

```bash
make size
```

## Cách nạp (Flash)

Ví dụ dùng OpenOCD + ST-Link:

```bash
make flash
```

Hoặc nạp thủ công:

```bash
openocd -f interface/stlink.cfg -f target/stm32f1x.cfg \
  -c "program build/firmware.bin verify reset exit"
```

## Xóa file bản dựng

```bash
make clean
```

## Minh chứng liên kết hồ sơ

- Dự án trong hồ sơ: *Xây dựng thư viện ngoại vi & Quy trình build Bare-metal cho STM32F103*
- Link repo: `https://github.com/TAHTP/stm32f103-baremetal` *(cập nhật sau khi push)*

## Giấy phép

BSD-3-Clause (xem đầu mỗi file nguồn).