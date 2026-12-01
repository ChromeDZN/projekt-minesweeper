volatile int *status = (volatile int*) 0x04000020;
volatile int *control = (volatile int*) 0x04000024;

volatile int *switches = (volatile int*) 0x04000010;

extern int height;
extern int width;

int cursor_x = 0;
int cursor_y = 0;

int get_sw(int index) {
//   *switches = (volatile int*) 0x04000010;
  int switch_value = *switches & 0x3ff;
  switch_value = 1 & (switch_value >> index);
  return switch_value;
}

int get_btn(void) {
  volatile int *button = (volatile int*) 0x040000d0;
  return *button & 0x1;
}

// SW1,SW0
// 01 = right, 10 left, 00 down, 11 up
void movement() {
    int sw0 = get_sw(0);
    int sw1 = get_sw(1);

    if (sw0 && sw1 && cursor_y != 0) {
        cursor_y--;
    } else if (!sw1 && !sw0 && cursor_y != (height - 1)) {
        cursor_y++;
    } else if (sw1 && !sw0 && cursor_x != 0) {
        cursor_x--;
    } else if (!sw1 && sw0 && cursor_x != (width - 1)) {
        cursor_x++;
    }
}

int get_action(void) {
    int sw2 = get_sw(2);
    int sw3 = get_sw(3);
    if (!sw2)
    {
        movement();
        return 3;
    } else {
        if (!sw3) {
            return 1;
        } else {
            return 2;
        }
    }
}