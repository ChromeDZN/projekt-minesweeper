// #include "game.c"
// #include "ui.c"
// #include "controls.c"

extern void action(int new_state, int x, int y);
extern void check_win();

extern void set_difficulty(int d);
extern void clear_board();
extern void set_mines();
extern void count_adjacent_loop();
extern void draw_bg();
extern void draw_board();
extern void draw_pixel(int x, int y, int color);
extern void update_board();
extern void start_screen(int selected);
extern void update_start_menu(int selected);
extern int menu_action(int *selected);
extern void draw_char(char c, int x, int y, int color);
extern int find_tile_x(int xIndex);
extern int find_tile_y(int yIndex);
extern int get_color(char c);
extern void draw_char_size(char c, int x, int y, int color, int size);
extern void draw_rect(int x, int y, int width, int height, int color);
extern void border_tile(int xIndex, int yIndex, int color);
extern void reveal_all_mines();
extern void board_end_banner(int won);
extern void end_screen(int won, int difficulty, int final_time, int flags_used, int revealed_safe);
extern int button_pressed();
extern int get_action();

extern void init_timer();
extern int update_timer();
extern void reset_timer();

extern int height;
extern int width;
extern int mines;
extern int board[16][16];
extern int state[16][16];
extern int cursor_x;
extern int cursor_y;
extern unsigned int seed;

extern int old_cursor_x;
extern int old_cursor_y;
extern volatile int *button;
extern int game_state;

extern int elapsed_seconds;

extern void set_bombs(int bombs);
extern void set_time();

int flags = 0;
int md = 0;
int main() {
    init_timer();
    while (1) {
        int selected = 0;
        reset_timer();
        set_time();
        start_screen(selected);
        while (1) {
            seed++;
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
        set_difficulty(selected);
        clear_board();
        set_mines();
        count_adjacent_loop();
        reset_timer();
        set_time();
        draw_bg();
        draw_board();

        cursor_x = 0;
        cursor_y = 0;
        old_cursor_x = 0;
        old_cursor_y = 0;
        flags = 0;
        border_tile(cursor_x, cursor_y, 0b11100000);
        while (1) {
            update_timer();
            set_time();
            set_bombs(mines - flags);
            if (button_pressed()) {
                int action_number = get_action();
                if (action_number == 3) {
                    border_tile(old_cursor_x, old_cursor_y, get_color(state[old_cursor_y][old_cursor_x]));
                    border_tile(cursor_x, cursor_y, 0b11100000);
                } else {
                    action(action_number, cursor_x, cursor_y);
                    update_board();
                    border_tile(cursor_x, cursor_y, 0b11100000);
                    if (action_number == 2 && state[cursor_y][cursor_x] == 2) {
                        flags++;
                    } else if (action_number == 2) {
                        flags--;
                    }
                }
                check_win();
                if (game_state == 1) {
                    break;
                } else if (game_state == 2) {
                    break;
                }
            }
        }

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

        end_screen(game_state == 2, selected, final_time, flags_used, revealed_safe);

        while (1) {
            update_timer();
            if (button_pressed()) {
                break;
            }
        }
    }
}