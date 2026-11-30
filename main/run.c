// #include "game.c"
// #include "ui.c"
// #include "controls.c"
// #include <stdio.h>
extern void set_difficulty(int d);
extern void clear_board();
extern void set_mines();
extern void count_adjacent();
extern void red_screen();
extern void draw_board();
extern void draw_pixel();

int main() {
    // printf("hello world");
    set_difficulty(2);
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
    red_screen();
    draw_pixel(200, 200, 0b11100000);
    draw_board();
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
    return 0;
}