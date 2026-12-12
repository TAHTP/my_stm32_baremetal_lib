# Startup code (folder `startup/`)

Thư mục này chứa các bản khởi động (startup) cho STM32F103C8T6 (ARM Cortex-M3).

## Danh sách file

| File | Ngôn ngữ | Mô tả |
|------|----------|-------|
| `my_startup_C.c` | C | Bản startup viết bằng **C**. Khởi tạo stack, vector table, sao chép `.data` từ Flash sang RAM, xóa `.bss`, rồi nhảy vào `main()`. |
| `my_startup_assembly.s` | Assembly | Bản startup viết bằng **Assembly**. Vector table + Reset Handler bằng assembly Cortex-M3. |
| `startup_stm32f103.s` | Assembly | Bản vector table đầy đủ (danh sách các IRQ handler của STM32F103), viết bằng assembly. |

## Cách dùng

Chỉ nên chọn **một trong hai** (`my_startup_C.c` hoặc `my_startup_assembly.s`) làm điểm vào (entry point) của firmware. File `startup_stm32f103.s` có thể dùng kèm nếu cần danh sách ngắt đầy đủ.

Mỗi file đều có thể build độc lập với Makefile ở thư mục gốc.
