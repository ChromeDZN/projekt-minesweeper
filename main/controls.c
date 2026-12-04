volatile int *status = (volatile int*) 0x04000020;
volatile int *control = (volatile int*) 0x04000024;
volatile int *periodl = (volatile int*) 0x04000028;
volatile int *periodh = (volatile int*) 0x0400002C;

volatile int *switches = (volatile int*) 0x04000010;
volatile int *button = (volatile int*) 0x040000d0;

volatile int *display_led = (volatile int*) 0x04000050;

extern int height;
extern int width;

int cursor_x = 0;
int cursor_y = 0;

int old_cursor_x = 0;
int old_cursor_y = 0;

int btn_cooldown = 0;

int tick_count = 0;
int elapsed_seconds = 0;

int get_sw(int index) {
//   *switches = (volatile int*) 0x04000010;
  int switch_value = *switches & 0x3ff;
  switch_value = 1 & (switch_value >> index);
  return switch_value;
}

int get_btn(void) {
  return *button & 0x1;
}

void init_timer(void) {
    btn_cooldown = 0;
    *status = 0;
    *periodh = 0x002D;
    *periodl = 0xC6C0;
    *control = 6;
    
    tick_count = 0;
    elapsed_seconds = 0;
}

void reset_timer() {
    tick_count = 0;
    elapsed_seconds = 0;
}

int update_timer(void) {
    if (*status & 1) {
        *status = 0;
        if (btn_cooldown > 0) {
            btn_cooldown--;
        }
        tick_count++;
        if (tick_count >= 10)
        {
            tick_count = 0;
            if (elapsed_seconds < 999)
            {
                elapsed_seconds++;
            }
            return 1;
        }
    }
    return 0;
}

int button_pressed() {
    int pressed = get_btn();

    if (pressed && btn_cooldown == 0) {
        btn_cooldown = 2;
        return 1;
    } 
    return 0;
}

void set_display(int display_number, int value) {
  display_led = (volatile int*) (0x04000050 + display_number*0x10);
  *display_led = value;
}
int numbers[10] = {0b01000000, 0b01111001, 0b00100100, 0b00110000, 0b00011001, 0b00010010, 0b00000010, 0b01111000, 0b00000000, 0b00010000}; 

void set_time() {
    set_display(0, numbers[elapsed_seconds % 10]);
    set_display(1, numbers[(elapsed_seconds / 10) % 10]);
    set_display(2, numbers[elapsed_seconds / 100]);
}

void set_bombs(int bombs) {
    set_display(3, 0b11111111);
    set_display(4, numbers[bombs % 10]);
    set_display(5, numbers[(bombs / 10) % 10]);
}

// SW1,SW0
// 01 = right, 10 left, 00 down, 11 up
void movement() {
    int sw0 = get_sw(0);
    int sw1 = get_sw(1);

    old_cursor_y = cursor_y;
    old_cursor_x = cursor_x;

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

int menu_action(int *selected) {
    if (get_sw(2)) {
        return 1; 
    }

    int sw0 = get_sw(0);
    int sw1 = get_sw(1);

    if (sw1 && sw0) {          
        *selected = (*selected + 2) % 3;
        return 2;
    } else if (!sw1 && !sw0) { 
        *selected = (*selected + 1) % 3;
        return 2;
    }
    return 0;
}