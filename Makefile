# Makefile for LPC2129 Calculator
CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy

# Flags
CFLAGS = -mcpu=arm7tdmi-s -g -O0 -Wall
LDFLAGS = -nostartfiles -T lpc2129.ld 

# Sources
SRCS = main.c lcd.c keypad.c

# Objects
OBJS = $(SRCS:.c=.o)

# Targets
all: calculator.hex

calculator.elf: $(OBJS) startup.o
	$(CC) $(LDFLAGS) -o $@ $^

calculator.hex: calculator.elf
	$(OBJCOPY) -O ihex $< $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

startup.o: startup.s
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o *.elf *.hex

# Note: startup.s and lpc2129.ld are required for actual compilation with GCC.
# If using Keil, add these .c files to the project 'Source Group 1'.
