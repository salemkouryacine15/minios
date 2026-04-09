#include "vga.h"

static uint32_t  terminal_row;
static uint32_t  terminal_column;
static uint8_t   terminal_color;
static uint16_t* terminal_buffer;

static void terminal_scroll() {
    for (uint32_t row = 0; row < VGA_HEIGHT - 1; row++)
        for (uint32_t col = 0; col < VGA_WIDTH; col++)
            terminal_buffer[row * VGA_WIDTH + col] =
                terminal_buffer[(row+1) * VGA_WIDTH + col];
    for (uint32_t col = 0; col < VGA_WIDTH; col++)
        terminal_buffer[(VGA_HEIGHT-1) * VGA_WIDTH + col] =
            vga_entry(' ', terminal_color);
    terminal_row = VGA_HEIGHT - 1;
}

void terminal_init(void) {
    terminal_row    = 0;
    terminal_column = 0;
    terminal_color  = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
    terminal_buffer = (uint16_t*)0xB8000;
    for (uint32_t y = 0; y < VGA_HEIGHT; y++)
        for (uint32_t x = 0; x < VGA_WIDTH; x++)
            terminal_buffer[y * VGA_WIDTH + x] = vga_entry(' ', terminal_color);
}

void terminal_setcolor(uint8_t color) { terminal_color = color; }

void terminal_putchar(char c) {
    if (c == '\n') {
        terminal_column = 0;
        if (++terminal_row == VGA_HEIGHT) terminal_scroll();
        return;
    }
    terminal_buffer[terminal_row * VGA_WIDTH + terminal_column] =
        vga_entry(c, terminal_color);
    if (++terminal_column == VGA_WIDTH) {
        terminal_column = 0;
        if (++terminal_row == VGA_HEIGHT) terminal_scroll();
    }
}

void terminal_write(const char* data, size_t size) {
    for (size_t i = 0; i < size; i++) terminal_putchar(data[i]);
}

void terminal_writestring(const char* data) {
    size_t len = 0;
    while (data[len]) len++;
    terminal_write(data, len);
}

void terminal_writehex(uint32_t n) {
    const char* h = "0123456789ABCDEF";
    char buf[11];
    buf[0]='0'; buf[1]='x'; buf[10]='\0';
    for (int i = 9; i >= 2; i--) { buf[i] = h[n & 0xF]; n >>= 4; }
    terminal_writestring(buf);
}

void terminal_writedec(uint32_t n) {
    if (n == 0) { terminal_putchar('0'); return; }
    char buf[12]; int i = 11; buf[i] = '\0';
    while (n > 0 && i > 0) { buf[--i] = '0' + (n % 10); n /= 10; }
    terminal_writestring(&buf[i]);
}
