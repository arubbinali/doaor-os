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

unsigned char inb(unsigned short port) {
    unsigned char value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

void outb(unsigned short port, unsigned char value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

void move_cursor(int spot) {
    outb(0x3D4, 0x0E);
    outb(0x3D5, (spot >> 8) & 0xFF);
    outb(0x3D4, 0x0F);
    outb(0x3D5, spot & 0xFF);
}

const char keymap[58] = {
    0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    0, 0, ' '
};

void kernel_main(void) {
    clear_screen();
    print("Welcome to Doaor OS", 0, 0x0A);
    print("Made by Arub", 1, 0x03);

    int spot = 3 * 80;

    move_cursor(spot);
    while (1) {
        
        if (inb(0x64) & 1) {
            unsigned char key = inb(0x60);

            if (key < 58 && keymap[key] != 0) {
                char c = keymap[key];

                if (c == '\b') {
                    if (spot > 3 * 80) {
                        spot--;
                        screen[spot * 2] = ' ';
                        move_cursor(spot);
                    }
                    
                    if (spot % 80 == 79) {
                        while (spot % 80 != 0 && screen[(spot - 1) * 2] == ' ') {
                            spot--;
                            move_cursor(spot);
                        }
                    }
                } 

                else if (c == '\n') {
                    spot += 80 - spot % 80;
                    move_cursor(spot);
                } 

                else if (c == '\t') {
                    spot += 4;
                    move_cursor(spot);
                } 

                else {
                    screen[spot * 2] = keymap[key];
                    screen[spot * 2 + 1] = 0x0F;
                    spot++;
                    move_cursor(spot);
                }
            }
        }
    }
}