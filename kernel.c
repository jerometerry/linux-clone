#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum vga_color {
	VGA_COLOR_BLACK = 0,
	VGA_COLOR_BLUE = 1,
	VGA_COLOR_GREEN = 2,
	VGA_COLOR_CYAN = 3,
	VGA_COLOR_RED = 4,
	VGA_COLOR_MAGENTA = 5,
	VGA_COLOR_BROWN = 6,
	VGA_COLOR_LIGHT_GREY = 7,
	VGA_COLOR_DARK_GREY = 8,
	VGA_COLOR_LIGHT_BLUE = 9,
	VGA_COLOR_LIGHT_GREEN = 10,
	VGA_COLOR_LIGHT_CYAN = 11,
	VGA_COLOR_LIGHT_RED = 12,
	VGA_COLOR_LIGHT_MAGENTA = 13,
	VGA_COLOR_LIGHT_BROWN = 14,
	VGA_COLOR_WHITE = 15,
};

static inline uint16_t vga_entry(unsigned char uc, enum vga_color fg, enum vga_color bg)
{
	return (uint16_t) uc | (uint16_t) fg << 8 | (uint16_t) bg << 12;
}

void kernel_main(uint32_t magic, uint32_t addr)
{
	(void)magic;
	(void)addr;

	uint16_t* terminal_buffer = (uint16_t*) 0xB8000;

	const size_t VGA_WIDTH = 80;
	const size_t VGA_HEIGHT = 25;

	for (size_t y = 0; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t index = y * VGA_WIDTH + x;
			terminal_buffer[index] = vga_entry(' ', VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
		}
	}

	const char* str = "Hello, Bare Metal World!";
	size_t index = 0;

	while (str[index] != '\0') {
		terminal_buffer[index] = vga_entry(str[index], VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
		index++;
	}
}
