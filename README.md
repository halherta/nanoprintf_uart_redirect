# nanoprintf_uart_redirect

Redirect `printf()` to a serial port on an STM32 using [nanoprintf](https://github.com/charlesnicholson/nanoprintf), a small single-header formatting library.

This is the sample project for the article [Redirecting printf to the serial port on the STM32 with Nanoprintf](https://hussamtalkstech.com/stm32_printf_nanoprintf/).

## Hardware and tools

- Nucleo-G474RE board (STM32G474RE)
- Arm GNU Toolchain (`arm-none-eabi-gcc`)
- CMake 3.22 or newer, and Ninja
- A serial terminal

## Build

```sh
git clone https://github.com/halherta/nanoprintf_uart_redirect.git
cd nanoprintf_uart_redirect
cmake --preset Release
cmake --build --preset Release
```

The firmware is written to `build/Release/nanoprintf_uart_redirect.elf`.

## Flash and run

With [STM32CubeProgrammer](https://www.st.com/en/development-tools/stm32cubeprog.html) installed:

```sh
STM32_Programmer_CLI -c port=SWD -w build/Release/nanoprintf_uart_redirect.elf -rst
```

Open the board's ST-LINK virtual COM port at **115200 baud, 8N1**. The program prints this block every 500 ms:

```
string: A dog and a lazy fox
char: a
int:  420000
float: 123.457
```

The port is LPUART1 (TX on PA2, RX on PA3).

## How it works

| File | Purpose |
|---|---|
| `Core/Src/retarget_nano.c` | Implements `printf()` on top of `npf_vpprintf()` |
| `Core/Inc/retarget_nano.h` | Declares `printf()` |
| `Core/Inc/npf_config.h` | Selects nanoprintf's formatting features |
| `Core/Inc/nanoprintf.h` | The nanoprintf library |
| `Core/Src/app_main.c` | Demo code, called from the CubeMX-generated `main()` |

Each `printf()` call collects its output in a 64-byte buffer on the stack and sends it with blocking `HAL_UART_Transmit()` calls. A `\r` is added before every `\n`.

`CMakeLists.txt` passes `-fno-builtin-printf` so the compiler does not replace or optimize `printf()` calls. Do not include `<stdio.h>` in files that use this `printf()`.

## Configuration

Turn features on or off in `npf_config.h`. Field width, precision and `%f` are enabled. Other options, such as `%e`, `%g`, `%lld`, `%zu` and `%b`, are disabled. To limit float formatting to single precision, uncomment `NANOPRINTF_USE_FLOAT_SINGLE_PRECISION`.

To use a different UART, change the handle in `retarget_nano.c` and initialize that peripheral.

## Limitations

Concurrent calls have separate buffers but share one UART. Output from an interrupt or a second task can be lost or interleaved. Add synchronization if you print from more than one context.

## Memory usage

Release build of this demo, as measured in the article:

| Setting | RAM | Flash |
|---|---|---|
| Default | 2240 B | 9120 B |
| Single precision | 2240 B | 9092 B |

For comparison, see the [Newlib-nano version](https://hussamtalkstech.com/stm32_printf_newlib_nano/).

## License

The original code and documentation in this project are released under the [MIT License](LICENSE).

The MIT License does **not** replace the licenses of third-party files:

| Component | License |
|---|---|
| `Core/Inc/nanoprintf.h`, by Charles Nicholson | 0BSD or Unlicense (see end of file) |
| `Drivers/STM32G4xx_HAL_Driver/` | See its `LICENSE.txt` (BSD-3-Clause by default) |
| `Drivers/CMSIS/` | Apache-2.0 (see the `LICENSE.txt` files) |
| STM32CubeMX-generated files, startup file and linker script | Copyright STMicroelectronics, under the terms in each file's header |

In generated files that carry an ST header, the MIT License applies only to the code added by this project's author.
