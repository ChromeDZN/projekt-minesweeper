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
extern void draw_pixel();
extern void update_board();
extern void start_screen();
extern void draw_char(char c, int x, int y, int color);
extern int find_tile_x(int xIndex);
extern int find_tile_y(int yIndex);
extern int get_color(char c);
extern void draw_char_size(char c, int x, int y, int color, int size);
extern void draw_rect(int x, int y, int width, int height, int color);
extern void border_tile(int xIndex, int yIndex, int color);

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
extern int *button;
extern int game_state;

extern int elapsed_seconds;

extern void set_bombs(int bombs);
extern void set_time();

int flags = 0;

int main() {
    init_timer();
    // action(2, 3, 2);
    
    // for (int y = 0; y < height; y++) {
    //     for (int x = 0; x < width; x++) {
    //         state[y][x] = 1;
    //         }
    // }
   
    int test = 1;
    if(test == 1) {
        while (1) {
            seed++;
            update_timer();
            reset_timer();
            set_time();
            if (button_pressed())
            {   
                set_difficulty(0);
                clear_board();
                set_mines();
                count_adjacent_loop();

                draw_bg();
                draw_board();

                cursor_x = 0;
                cursor_y = 0;
                old_cursor_x = 0;
                old_cursor_y = 0;
                flags = 0;
                border_tile(cursor_x, cursor_y, 0b11100000);
                while (1)
                {
                    update_timer();
                    set_time();
                    set_bombs(mines - flags);
                    if (button_pressed())
                    {
                        int action_number = get_action();
                        if (action_number == 3) {
                            border_tile(old_cursor_x, old_cursor_y, get_color(state[old_cursor_y][old_cursor_x]));
                            border_tile(cursor_x, cursor_y, 0b11100000);
                        } else {
                            action(action_number, cursor_x, cursor_y);
                            update_board();
                            border_tile(cursor_x, cursor_y, 0b11100000);
                            if (action_number == 2 && state[cursor_y][cursor_x] == 2)
                            {
                                flags++;
                            } else if (action_number == 2) {
                                flags--;
                            }
                            
                        }
                        check_win();
                        if (game_state == 1) {
                            //lose
                            break;
                        } else if(game_state == 2) {
                            //win
                            break;
                        }
                    }
                    
                }
            
            }
        }
    }  
    else if (test == 2) {
        start_screen();
        // draw_char('A', 50, 50, 0xFF);
        // draw_char_size('A', 100, 100, 0xFF, 1);
        // draw_rect(160, 160, 20, 20, 0xFF);
    }
    return 0;
}