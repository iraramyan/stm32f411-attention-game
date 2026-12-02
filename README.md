# STM32F411 Attention Game
 
A reaction-time game for the STM32F411 (Black Pill) written in bare-metal C with no HAL and no vendor libraries.
 
You start a round over a serial terminal, get a 3-2-1 countdown with beeps and flashes, and then wait for the LED to light up at a random moment. Press the button as fast as you can. The board reports your reaction time in milliseconds.

![demo](./demo.gif)
 
## How the game works
 
1. Open a serial terminal. The board prints `Type S to start the game.`
2. Send `s` or `S`. Any other character prints `Did you mean "s"?`, and newlines are ignored.
3. The countdown runs: the buzzer and LED pulse on `3`, `2` and `1`, and each number is printed over UART.
4. `Attention!` is printed with a long buzzer tone.
5. After a random delay of 1 to 5 seconds, the LED turns on.
6. Press the button. The board prints `You caught the LED in N ms!!`
7. Press the RESET button on the board to play again.
   
## Hardware
 
| Pin | Function | Notes |
|-----|----------|-------|
| PA2 | USART2 TX | to the RX of a USB-UART adapter |
| PA3 | USART2 RX | to the TX of a USB-UART adapter |
| PB0 | Button input | internal pull-down enabled, so the button should connect PB0 to 3.3V |
| PB1 | LED | active high |
| PB2 | Buzzer | active high |
 
You will also need an ST-Link V2 for flashing and a USB-UART adapter for the serial connection.
 
## Software requirements
 
- `arm-none-eabi-gcc` toolchain (including `objcopy` and `size`)
- `make`
- `st-flash` from [stlink](https://github.com/stlink-org/stlink)
- A serial terminal, for example `picocom`, `minicom` or `screen`
## Build and flash
 
```sh
make          # builds firmware.elf and firmware.bin, then prints the size
make flash    # writes firmware.bin to 0x08000000 with st-flash
make clean    # removes build artifacts
```
 
Then connect to the serial port at **115200 baud, 8N1**:
 
```sh
picocom -b 115200 /dev/ttyUSB0
```
 
## Project structure
 
```
.
├── main.c          # game logic, UART command loop, random delay, result formatting
├── clock.c         # system clock setup (HSE + PLL to 100 MHz)
├── timer.c         # TIM2 free-running counter and blocking delay_ms()
├── uart.c          # USART2 init and string transmit
├── gpio.c          # pin modes, alternate functions, LED and buzzer helpers
├── startup.s       # vector table and Reset_Handler
├── linker.ld       # memory layout (512K flash, 128K RAM)
├── include/
│   ├── registers.h # register address definitions
│   └── *.h         # module headers
└── Makefile
```
 
## How it works
 
**Clock.** The 25 MHz external oscillator (HSE) feeds the PLL with M=25, N=200, P=2, giving a 100 MHz system clock. Flash is set to 3 wait states with the prefetch, instruction cache and data cache enabled. The APB1 bus is divided by 2, so it runs at 50 MHz.
 
**Timing.** TIM2 is a 32-bit free-running counter. With a prescaler of 9999 on its 100 MHz timer clock, it ticks 10 times per millisecond, which gives 0.1 ms resolution. `delay_ms()` is a blocking delay built on the counter, and the reaction time is measured by subtracting two counter readings.
 
**UART.** USART2 runs at 115200 baud (BRR = 434 on the 50 MHz APB1 clock).
 
**Randomness.** The random wait is derived from the current TIM2 counter value run through a pseudo-random number generator, scaled to the range 1000 to 5000 ms. Since the counter value depends on when you typed `s`, it is different every round.
 
## Known limitations

- Button presses during the countdown and random wait are not detected, because the code is inside blocking delays at that point.
- The game is single-shot per reset: after a round, you need to press RESET to play again.

## Next steps
 
- Detect false starts properly using a GPIO interrupt on the button
- Allow replay without pressing RESET 
