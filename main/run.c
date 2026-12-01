// #include "game.c"
// #include "ui.c"
// #include "controls.c"
// #include <stdio.h>
extern void set_difficulty(int d);
extern void clear_board();
extern void set_mines();
extern void count_adjacent();
extern void draw_bg();
extern void draw_board();
extern void draw_pixel();
extern void update_board();
extern void draw_char(char c, int x, int y, int color);
extern int find_tile_x(int xIndex);
extern int find_tile_y(int yIndex);
extern int get_color(char c);

extern int height;
extern int width;
extern int board[16][16];
extern int state[16][16];
extern int cursor_x;
extern int cursor_y;
int main() {
    // printf("hello world");
    set_difficulty(0);
    clear_board();
    set_mines();
    count_adjacent();
    
    // for (int i = 0; i < height; i++) {
    //     for (int j = 0; j < width; j++) {
    //         printf("%d ", state[i][j]);
    //     }
    //     printf("\n");
    // }
    // printf("\n");
    // for (int i = 0; i < height; i++) {
    //     for (int j = 0; j < width; j++) {
    //         printf("%d ", board[i][j]);
    //     }
    //     printf("\n");
    // }
    // printf("\n");
    // action(2, 3, 2);
    draw_bg();
    draw_board();
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            state[y][x] = 1;
            }
    }
    update_board();
    draw_char('8',75, 35,0b11100000);
    draw_char('1', find_tile_x(1), find_tile_y(1), 0b11100000);  // inside a tile
    draw_char('*', 75, 60, 0b11100000);                          // on plain background
    draw_char('1', 75, 80, 0b11100000);
    // draw_pixel(200, 200, 0b11100000);
    // draw_board();
    // // draw_char('2',75,35);
    // int x = find_tile_x(1);
    // int y = find_tile_y(0);
    // draw_char('1',x,y, get_color('1'));
    // x = find_tile_x(1);
    // y = find_tile_y(1);
    // draw_char('3',x,y, get_color('2'));
    // x = find_tile_x(1);
    // y = find_tile_y(2);
    // draw_char('2',x,y, get_color('3'));
    // x = find_tile_x(1);
    // y = find_tile_y(3);
    // draw_char('4',x,y, get_color('4'));
    // x = find_tile_x(1);
    // y = find_tile_y(4);
    // draw_char('5',x,y, get_color('5'));
    // x = find_tile_x(1);
    // y = find_tile_y(5);
    // draw_char('6',x,y, get_color('6'));
    // x = find_tile_x(1);
    // y = find_tile_y(6);
    // draw_char('7',x,y, get_color('7'));
    // x = find_tile_x(1);
    // y = find_tile_y(7);
    // draw_char('8',x,y, get_color('8'));
    // x = find_tile_x(2);
    // y = find_tile_y(1);
    // draw_char('0',x,y, get_color('0'));
    // for (int i = 0; i < height; i++) {
    //     for (int j = 0; j < width; j++) {
    //         printf("%d ", state[i][j]);
    //     }
    //     printf("\n");
    // }
    // printf("\n");
    // action(2, 3, 2);
    // for (int i = 0; i < height; i++) {
    //     for (int j = 0; j < width; j++) {
    //         printf("%d ", state[i][j]);
    //     }
    //     printf("\n");
    // }
    // printf("\n");
    while (1) {}
    return 0;
}