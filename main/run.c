// External functions from game.c
extern void action(int new_state, int x, int y);
extern void check_win();
extern void set_difficulty(int d);
extern void clear_board();
extern void set_mines();
extern void count_adjacent_loop();
extern void reveal_all_mines();

// External functions from ui.c
extern void draw_rect(int x, int y, int width, int height, int color);
extern void draw_board();
extern void update_board();
extern void start_screen();
extern void update_start_menu(int selected);
extern int get_color(char c);
extern void fill_tile(int xIndex, int yIndex, int color, int fill);
extern void board_end_banner(int won);
extern void end_screen(int won, int difficulty, int final_time, int flags_used, int revealed_safe);

// External functions from controls.c
extern int button_pressed();
extern int get_action();
extern void init_timer();
extern int update_timer();
extern void reset_timer();
extern int menu_action(int *selected);
extern void set_bombs(int bombs);
extern void set_time();

// External game state variables from game.c
extern int height;
extern int width;
extern int mines;
extern int board[16][16];
extern int state[16][16];
extern unsigned int seed;
extern int game_state;

// External input and timer variables from controls.c
extern int cursor_x;
extern int cursor_y;
extern int old_cursor_x;
extern int old_cursor_y;
extern int elapsed_seconds;

// Number of flags placed
int flags = 0;

/**
 *  Main loop for the entire program, contains an inner game loop for each round of minesweeper
 * Begins with start screen where you choose difficulty, then it initializes and sets up the game and begins the game loop
 * End screen after every round
 * 
 * Returns: 0 (You can never exit the main loop)
 * 
 * Author: Yassin & Arnav (Yassin handled gameplay loop, outer loop and seed generation, and arnav handled initialization and ui)
 */
int main() {
    init_timer();
    while (1) {
        // Start screen and reset display
        int selected = 0;
        reset_timer();
        set_time();
        set_bombs(0);
        start_screen();
        while (1) {
            seed++; // Seed used for generating bombs is set when the user finally chooses a difficulty
            update_timer();

            if (button_pressed()) {
                int result = menu_action(&selected);
                if (result == 1) {
                    break;
                } else if (result == 2) {
                    update_start_menu(selected);
                }
            }
        }

        // Board initialization
        set_difficulty(selected);
        clear_board();
        set_mines();
        count_adjacent_loop();
        reset_timer();
        set_time();
        draw_rect(0,0,320,240,0x49); // Background
        draw_board();

        cursor_x = 0;
        cursor_y = 0;
        old_cursor_x = 0;
        old_cursor_y = 0;
        flags = 0;
        fill_tile(cursor_x, cursor_y, 0b11100000, 0);

        // Main gameplay loop,
        while (1) {
            update_timer();
            set_time();
            set_bombs(mines - flags);
            if (button_pressed()) {
                int action_number = get_action();
                if (action_number == 3) { // Change selected tile and change highlighted tile
                    fill_tile(old_cursor_x, old_cursor_y, get_color(state[old_cursor_y][old_cursor_x]), 0);
                    fill_tile(cursor_x, cursor_y, 0b11100000, 0);
                } else { // Reveal or flag and redraw board and cursor
                    action(action_number, cursor_x, cursor_y);
                    update_board();
                    fill_tile(cursor_x, cursor_y, 0b11100000, 0);
                }
                check_win();
                if (game_state == 1) {
                    break;
                } else if (game_state == 2) {
                    break;
                }
            }
        }

        // Calculate round statistics
        int final_time = elapsed_seconds;
        int flags_used = 0;
        int revealed_safe = 0;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (state[y][x] == 2) {
                    flags_used++;
                }
                if (state[y][x] == 1 && board[y][x] != 9) {
                    revealed_safe++;
                }
            }
        }

        // Reveal all mines and show end game message for 3 seconds
        reveal_all_mines();
        update_board();
        board_end_banner(game_state == 2);

        reset_timer();
        int delay = 0;
        while (delay < 3) {
            if (update_timer()) {
                delay++;
            }
        }

        // Show end screen and stats until button is pressed
        end_screen(game_state == 2, selected, final_time, flags_used, revealed_safe);

        while (1) {
            update_timer();
            if (button_pressed()) {
                break;
            }
        }
    }
}