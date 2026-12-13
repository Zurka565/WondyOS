extern "C" void clear_screen(unsigned char color) {
    unsigned char* vga = (unsigned char*)0xA0000;
    for (int i = 0; i < 320 * 200; i++) {
        vga[i] = color;
    }
}

extern "C" void put_pixel(int x, int y, unsigned char color) {
    if (x >= 0 && x < 320 && y >= 0 && y < 200) {
        ((unsigned char*)0xA0000)[y * 320 + x] = color;
    }
}
