volatile char *screen = (volatile char *)0xB8000;

void clear_screen(void) {
    for (int n = 0; n < 80 * 25; n++) {
        screen[n * 2] = ' ';
        screen[n * 2 + 1] = 0x0F;
    }
}

void print(const char *text, int row, char colour) {
    for (int i = 0; text[i] != '\0'; i++) {
        int n = row * 80 + i;
        screen[n * 2] = text[i];
        screen[n * 2 + 1] = colour;
    }
}

void kernel_main(void) {
    clear_screen();
    print("Welcome to Doaor OS", 0, 0x0A);
    print("Made by Arub", 1, 0x03);
    
}