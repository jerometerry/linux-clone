## Learning the Linux Kernel - The Hard Way

I want to learn the Linux Kernel fundamentals, the hard way. I want to start where Linux started
in 1991 - with an Intel 386 process based machine.

## Tools

That's a challenge since I have a 2025 M4 MacBook Air. I'll use QEMU to emulate an i386.

Compiling code for the 386 requires an i868-elf cross-compiler to generate 32-bit x86 machine code.

```bash
brew install qemu

brew install i686-elf-binutils

brew install i686-elf-gcc
```

Verify toolchain

```bash
jerometerry@Jeromes-Air ~ % i686-elf-gcc -v
Using built-in specs.
COLLECT_GCC=i686-elf-gcc
COLLECT_LTO_WRAPPER=/opt/homebrew/Cellar/i686-elf-gcc/16.1.0/libexec/gcc/i686-elf/16.1.0/lto-wrapper
Target: i686-elf
Configured with: ../configure --target=i686-elf --prefix=/opt/homebrew/Cellar/i686-elf-gcc/16.1.0 --infodir=/opt/homebrew/Cellar/i686-elf-gcc/16.1.0/share/info/i686-elf --disable-nls --without-isl --without-headers --with-as=/opt/homebrew/opt/i686-elf-binutils/bin/i686-elf-as --with-ld=/opt/homebrew/opt/i686-elf-binutils/bin/i686-elf-ld --with-system-zlib --enable-languages=c,c++
Thread model: single
Supported LTO compression algorithms: zlib zstd
gcc version 16.1.0 (GCC)

```

## Files

boot.s
kernel.c
linker.ld

## Compiling

```bash
i686-elf-as boot.s -o boot.o
i686-elf-gcc -c kernel.c -o kernel.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra
```

## Linking

```bash
i686-elf-gcc -T linker.ld -o myos.bin -ffreestanding -O2 -nostdlib boot.o kernel.o -lgcc
```

## Running

```bash
qemu-system-i386 -kernel myos.bin
```

## Adding Makefile

With those commands working, now I want to convert them into Makefile

```Makefile
CC = i686-elf-gcc
AS = i686-elf-as

CFLAGS = -std=gnu99 -ffreestanding -O2 -Wall -Wextra
LDFLAGS = -T linker.ld -ffreestanding -O2 -nostdlib

TARGET = myos.bin
OBJS = boot.o kernel.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^ -lgcc

boot.o: boot.s
	$(AS) $< -o $@

kernel.o: kernel.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET)

run: $(TARGET)
	qemu-system-i386 -kernel $(TARGET)

```
