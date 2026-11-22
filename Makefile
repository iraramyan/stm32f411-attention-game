TARGET  = firmware
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CPU     = -mcpu=cortex-m4 -mthumb
CFLAGS  = $(CPU) -O0 -g -ffreestanding -Wall -MMD -MP -Iinclude
ASFLAGS = $(CPU) -g
LDFLAGS = $(CPU) -nostartfiles --specs=nano.specs --specs=nosys.specs -T linker.ld

OBJS = startup.o main.o clock.o timer.o uart.o gpio.o

all: $(TARGET).elf $(TARGET).bin
	$(SIZE) $(TARGET).elf

$(TARGET).elf: $(OBJS) linker.ld
	$(CC) $(LDFLAGS) $(OBJS) -o $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.s
	$(CC) $(ASFLAGS) -c $< -o $@

flash: $(TARGET).bin
	st-flash write $(TARGET).bin 0x08000000

clean:
	rm -f *.o *.d $(TARGET).elf $(TARGET).bin

-include $(OBJS:.o=.d)

.PHONY: all flash clean
