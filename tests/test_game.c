#include <CUnit/Basic.h>
#include <CUnit/CUnit.h>

extern int board[16][16];
extern int state[16][16];
extern int width;
extern int height;
extern int mines;
extern int game_state;
extern unsigned int seed;

extern void set_difficulty(int mode);
extern void clear_board(void);
extern void set_mines(void);
extern int count_adjacent(int xIndex, int yIndex, int searchMines);
extern void count_adjacent_loop(void);
extern void reveal_neighbours(int x, int y);
extern void action(int new_state, int x, int y);
extern void check_win(void);
extern void reveal_all_mines(void);

int flags = 0;  

void test_set_difficulty(void){
    set_difficulty(0);
    CU_ASSERT_EQUAL(width, 8);
    CU_ASSERT_EQUAL(height, 8);
    CU_ASSERT_EQUAL(mines, 10);
    set_difficulty(1);
    CU_ASSERT_EQUAL(width, 12);
    CU_ASSERT_EQUAL(height, 12);
    CU_ASSERT_EQUAL(mines, 25);
    set_difficulty(2);
    CU_ASSERT_EQUAL(width, 16);
    CU_ASSERT_EQUAL(height, 16);
    CU_ASSERT_EQUAL(mines, 40);
}

void test_clear_board(void){
    board[0][1] = 9;
    board[2][3] = 2;
    state[2][3] = 2;
    state[11][11] = 1;
    game_state = 2;
    clear_board();
    for (int y=0; y<16;y++){
        for (int x=0; x<16;x++){
            CU_ASSERT_EQUAL(board[y][x], 0);
            CU_ASSERT_EQUAL(state[y][x], 0);
        }
    }
    CU_ASSERT_EQUAL(game_state, 0);
}

void test_count_adjacent_mines(void) {
    set_difficulty(0);
    clear_board();
    board[0][0] = 9;
    board[0][1] = 9;
    board[1][0] = 9;

    CU_ASSERT_EQUAL(count_adjacent(1, 1, 1), 3);
    CU_ASSERT_EQUAL(count_adjacent(0, 0, 1), 2);
    CU_ASSERT_EQUAL(count_adjacent(5, 5, 1), 0);
}

void test_count_adjacent_flags(void) {
    set_difficulty(0);
    clear_board();
    state[0][0] = 2;
    state[0][1] = 2; 
    state[1][0] = 1; 

    CU_ASSERT_EQUAL(count_adjacent(1, 1, 0), 2);
    CU_ASSERT_EQUAL(count_adjacent(5, 5, 0), 0);
}

void test_count_adjacent_loop(void) {
    set_difficulty(0);
    clear_board();
    board[0][0] = 9;
    board[0][2] = 9;
    count_adjacent_loop();
    CU_ASSERT_EQUAL(board[0][0], 9);
    CU_ASSERT_EQUAL(board[0][1], 2);
    CU_ASSERT_EQUAL(board[1][1], 2);
    CU_ASSERT_EQUAL(board[1][0], 1);
    CU_ASSERT_EQUAL(board[5][5], 0);
}

void test_reveal_neighbours(void) {
    set_difficulty(0);
    clear_board();
    flags = 0;

    for (int y = 0; y < height; y++) {
        board[y][2] = 9;
    }
    count_adjacent_loop();
    state[0][0] = 2;

    reveal_neighbours(0, 4);

    CU_ASSERT_EQUAL(state[0][0], 2);
    CU_ASSERT_EQUAL(state[4][0], 1);
    CU_ASSERT_EQUAL(state[4][1], 1);
    CU_ASSERT_EQUAL(state[4][2], 0);
    CU_ASSERT_EQUAL(state[4][5], 0);
}
void test_action_flags(void) {
    set_difficulty(0);
    clear_board();
    flags = 0;
    board[0][0] = 9;
    count_adjacent_loop();

    action(2, 0, 0);
    CU_ASSERT_EQUAL(state[0][0], 2);
    CU_ASSERT_EQUAL(flags, 1);

    action(1, 0, 0);
    CU_ASSERT_EQUAL(state[0][0], 2);
    CU_ASSERT_EQUAL(game_state, 0);

    action(2, 0, 0);
    CU_ASSERT_EQUAL(state[0][0], 0);
    CU_ASSERT_EQUAL(flags, 0);

    action(1, 5, 5);
    action(2, 5, 5);
    CU_ASSERT_EQUAL(state[5][5], 1);
    CU_ASSERT_EQUAL(flags, 0);
}

int main(){
    if (CU_initialize_registry() != CUE_SUCCESS) {
        return CU_get_error();
    }

}