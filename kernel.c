#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define VGA_MEMORY_ADDRESS 0xB8000
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

enum vga_color {
	VGA_COLOR_BLACK = 0,
	VGA_COLOR_LIGHT_GREEN = 10,
	VGA_COLOR_WHITE = 15,
};

static inline uint16_t vga_entry(unsigned char uc, enum vga_color fg, enum vga_color bg)
{
	return (uint16_t) uc | (uint16_t) fg << 8 | (uint16_t) bg << 12;
}

size_t terminal_row = 0;
size_t terminal_column = 0;
uint16_t* terminal_buffer = (uint16_t*) VGA_MEMORY_ADDRESS;

void print_char(char c, enum vga_color color) {
	if (c == '\n') {
		terminal_column = 0;
		terminal_row++;
		return;
	}

	size_t index = terminal_row * VGA_WIDTH + terminal_column;
	terminal_buffer[index] = vga_entry(c, color, VGA_COLOR_BLACK);
	terminal_column++;

	if (terminal_column >= VGA_WIDTH) {
		terminal_column = 0;
		terminal_row++;
	}
}

void print_string(const char* str, enum vga_color color) {
	for (size_t i = 0; str[i] != '\0'; i++) {
		print_char(str[i], color);
	}
}

void print_hex_32(uint32_t num) {
	print_string("0x", VGA_COLOR_WHITE);
	for (int i = 28; i >= 0; i -= 4) {
		uint32_t nibble = (num >> i) & 0xF;
		if (nibble < 10) print_char('0' + nibble, VGA_COLOR_WHITE);
		else             print_char('A' + (nibble - 10), VGA_COLOR_WHITE);
	}
}

void print_hex_8(uint8_t num) {
	for (int i = 4; i >= 0; i -= 4) {
		uint8_t nibble = (num >> i) & 0xF;
		if (nibble < 10) print_char('0' + nibble, VGA_COLOR_WHITE);
		else             print_char('A' + (nibble - 10), VGA_COLOR_WHITE);
	}
}

void kernel_main(uint32_t magic, uint32_t addr)
{
	(void)magic;
	(void)addr;

	for (size_t i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
		terminal_buffer[i] = vga_entry(' ', VGA_COLOR_WHITE, VGA_COLOR_BLACK);
	}

	uint32_t base_val = 0xAB;

	print_string("Part 1: The Left Shift (CPU Math)\n", VGA_COLOR_LIGHT_GREEN);

	print_string("base_val << 0  : ", VGA_COLOR_WHITE);
	print_hex_32(base_val << 0);
	print_char('\n', VGA_COLOR_WHITE);

	print_string("base_val << 8  : ", VGA_COLOR_WHITE);
	print_hex_32(base_val << 8);
	print_char('\n', VGA_COLOR_WHITE);

	print_string("base_val << 16 : ", VGA_COLOR_WHITE);
	print_hex_32(base_val << 16);
	print_char('\n', VGA_COLOR_WHITE);

	print_string("base_val << 24 : ", VGA_COLOR_WHITE);
	print_hex_32(base_val << 24);
	print_char('\n', VGA_COLOR_WHITE);

	print_string("\nPart 2: Little-Endian Storage in RAM\n", VGA_COLOR_LIGHT_GREEN);

	uint32_t full_val = 0xAABBCCDD;

	print_string("Saving 0xAABBCCDD to memory...\n", VGA_COLOR_WHITE);

	uint8_t* byte_inspector = (uint8_t*)&full_val;

	for (int i = 0; i < 4; i++) {
		print_string("RAM Address +", VGA_COLOR_WHITE);
		print_char('0' + i, VGA_COLOR_WHITE);
		print_string(" : 0x", VGA_COLOR_WHITE);
		print_hex_8(byte_inspector[i]);
		print_char('\n', VGA_COLOR_WHITE);
	}
}
