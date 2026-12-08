// Memory mapped registers for timer on dtekv board
volatile int *status = (volatile int*) 0x04000020;
volatile int *control = (volatile int*) 0x04000024;
volatile int *periodl = (volatile int*) 0x04000028;
volatile int *periodh = (volatile int*) 0x0400002C;

// Memory mapped registers for switches and button on dtekv board
volatile int *switches = (volatile int*) 0x04000010;
volatile int *button = (volatile int*) 0x040000d0;

// Memory mapped register for led display on dtekv board
static volatile int * const display_led = (volatile int*) 0x04000050;

// Width and height of the game board
extern int height;
extern int width;

// Coordinates of the currently selected tile
int cursor_x = 0;
int cursor_y = 0;

// Coordinates of the previously selected tile
int old_cursor_x = 0;
int old_cursor_y = 0;

// Cooldown for button inputs in 100 ms intervals
int btn_cooldown = 0;

// Time values
int tick_count = 0;
int elapsed_seconds = 0;

/** 
 * Reads a switches value
 * 
 * index: Switch index 0-9, right to left
 * Returns: 1 if the switch is flipped up, 0 if flipped down
 * 
 * Author: Yassin
*/
int get_sw(int index) {
  int switch_value = *switches & 0x3ff;
  switch_value = 1 & (switch_value >> index);
  return switch_value;
}
/**
 * Reads the buttons value
 * 
 * Returns: 1 if the button is being pushed, 0 otherwise
 * 
 * Author: Yassin
 */
int get_btn(void) {
  return *button & 0x1;
}

/**
 * Initializes the timer and resets time values
 * 
 * Author: Yassin
 */
void init_timer(void) {
    btn_cooldown = 0;
    *status = 0;
    *periodh = 0x002D;
    *periodl = 0xC6C0;
    *control = 6;
    
    tick_count = 0;
    elapsed_seconds = 0;
}

/**
 * Resets time values
 * 
 * Author: Yassin
 */
void reset_timer(void) {
    tick_count = 0;
    elapsed_seconds = 0;
}

/**
 * Updates time values and button cooldown every tick
 * 
 * Returns: 1 if a second has just passed, 0 if not
 * 
 * Author: Yassin
 */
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

/**
 * Checks if the button has been pressed and it's not on cooldown
 * 
 * Returns: 1 if the button press was successful, 0 otherwise
 * 
 * Author: Yassin
 */
int button_pressed(void) {
    int pressed = get_btn();

    if (pressed && btn_cooldown == 0) {
        btn_cooldown = 4;
        return 1;
    } 
    return 0;
}

/**
 * Sets the value of one of the led number displays on the dtekv board
 * 
 * display_number: index of display led 0-5, right to left
 * value: binary representation of which parts of the led display turns on, forms a number usually
 * 
 * Author: Yassin
 */
void set_display(int display_number, int value) {
  display_led[display_number*4] = value;
//   *display_led = value;
}

// binary representation of the numbers 0-9 for an led display on dtekv board
const int numbers[10] = {
    0b01000000, 0b01111001, 0b00100100, 
    0b00110000, 0b00011001, 0b00010010, 
    0b00000010, 0b01111000, 0b00000000, 
    0b00010000
}; 

/**
 * Displays the time on the led display of the dtekv board
 * 
 * Author: Yassin
 */
void set_time(void) {
    set_display(0, numbers[elapsed_seconds % 10]);
    set_display(1, numbers[(elapsed_seconds / 10) % 10]);
    set_display(2, numbers[elapsed_seconds / 100]);
}

/**
 * Displays the number of bombs remaining on the led display of the dtekv board
 * 
 * bombs: number of bombs left, calculated total bombs - number of flags set down
 * 
 * Author: Yassin
 */
void set_bombs(int bombs) {
    set_display(3, 0b11111111);
    set_display(4, numbers[bombs % 10]);
    set_display(5, numbers[(bombs / 10) % 10]);
}

/**
 * Changes the currently selected tile based on user input on the switches
 * SW1,SW0 
 * 01 = right, 10 left, 00 down, 11 up
 * 
 * Author: Yassin
 */
void movement(void) {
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

/**
 * Reads the action type of the users current action based on user input on the switches
 * Does call movement which performs movement directly if action was movement
 * 
 * Returns: Action type based on the switches sw3 and sw2, shown here:
 * sw3,sw2
 * 00 = movement, 10 = movement, 01 = reveal, 11 = flag
 * 
 * Author: Yassin
 */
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

/**
 * Reads the action type of the users current action based on user input on the switches
 * in the main menu. Does change the currently selected option if moving.
 * 
 * selected: Index of selected menu option
 * 
 * Returns: 1 if user selects an option, 2 if moving up or down, 0 otherwise
 * 
 * Author: Arnav
 */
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