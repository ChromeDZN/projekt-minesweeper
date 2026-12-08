#include <CUnit/Basic.h>
#include <CUnit/CUnit.h>

// External game state variables from game.c
extern int board[16][16];
extern int state[16][16];
extern int width;
extern int height;
extern int mines;
extern int game_state;
extern unsigned int seed;

// External game logic functions from game.c
extern void set_difficulty(int mode);
extern void clear_board(void);
extern void set_mines(void);
extern int count_adjacent(int xIndex, int yIndex, int searchMines);
extern void count_adjacent_loop(void);
extern void reveal_neighbours(int x, int y);
extern void action(int new_state, int x, int y);
extern void check_win(void);
extern void reveal_all_mines(void);

// Global flag counter required by game.c
int flags = 0;  

/**
 * Tests that set_difficulty sets correct dimensions and amount of mines for all 3 difficulties
 * 
 * Author: Arnav
 */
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

/**
 * Tests that clear_board zeroes out the entirety of board and state and sets game state to 0
 * 
 * Author: Arnav
 */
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

/**
 * Tests count_adjacent when counting neighbouring mines, also tests edge cases on the borders and corners
 * 
 * Author: Arnav
 */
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

/**
 * Tests count_adjacent when counting neighbouring flagged tiles, also tests edge cases on the borders and corners
 * 
 * Author: Arnav
 */
void test_count_adjacent_flags(void) {
    set_difficulty(0);
    clear_board();
    state[0][0] = 2;
    state[0][1] = 2; 
    state[1][0] = 1; 

    CU_ASSERT_EQUAL(count_adjacent(1, 1, 0), 2);
    CU_ASSERT_EQUAL(count_adjacent(5, 5, 0), 0);
}

/**
 * Tests that count_adjacent_loop fills out the entire board with accurate mine counts
 * 
 * Author: Arnav
 */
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

/**
 * Tests that reveal_neighbours reveals the correct neighbours and "propagates" (doesn't stop at the directly adjacent tiles)
 * 
 * Author: Arnav
 */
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

/**
 * Tests placing and removing flags, flagged tiles being unable to be revealed and ignoring flags on already revealed tiles
 * 
 * Author: Arnav
 */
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

/**
 * Tests that revealing a mine sets game_state to 1 (loss)
 * 
 * Author: Arnav
 */
void test_action_reveal_mine(void) {
    set_difficulty(0);
    clear_board();
    flags = 0;
    mines = 1;
    board[2][2] = 9;
    count_adjacent_loop();

    action(1, 2, 2);
    check_win();

    CU_ASSERT_EQUAL(state[2][2], 1);
    CU_ASSERT_EQUAL(game_state, 1);
}

/**
 * Tests revealing adjacent tiles when an already revealed tile has enough adjacent flags
 * 
 * Author: Arnav
 */
void test_action_clear_valid(void) {
    set_difficulty(0);
    clear_board();
    flags = 0;
    mines = 1;
    board[0][1] = 9;
    count_adjacent_loop();

    action(1, 0, 0);
    action(1, 0, 0);
    CU_ASSERT_EQUAL(state[1][0], 0);

    action(2, 1, 0);
    action(1, 0, 0);
    CU_ASSERT_EQUAL(state[1][0], 1);
    CU_ASSERT_EQUAL(state[1][1], 1);
    CU_ASSERT_EQUAL(game_state, 0);
}

/**
 * Tests revealing adjacent tiles when an already revealed tile has enough adjacent flags leads to 
 * a loss if flags were placed incorrectly
 * 
 * Author: Arnav
 */
void test_action_clear_wrong(void) {
    set_difficulty(0);
    clear_board();
    flags = 0;
    mines = 1;
    board[0][1] = 9;
    count_adjacent_loop();

    action(1, 0, 0); 
    action(2, 0, 1); 
    action(1, 0, 0);

    CU_ASSERT_EQUAL(state[0][1], 1);
    CU_ASSERT_EQUAL(game_state, 1);
}

/**
 * Tests that check_win keeps game_state at 0 (still playing) until win conditions are met (all non-mine tiles revealed)
 * and then sets it to 2 (win)
 * 
 * Author: Arnav
 */
void test_check_win(void) {
    set_difficulty(0);
    clear_board();
    flags = 0;
    mines = 1;
    board[7][7] = 9;
    count_adjacent_loop();
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (!(x == 7 && y == 7) && !(x == 0 && y == 0)) {
                state[y][x] = 1;
            }
        }
    }
    check_win();
    CU_ASSERT_EQUAL(game_state, 0);
    action(1, 0, 0);
    check_win();
    CU_ASSERT_EQUAL(game_state, 2);
}

/**
 * Tests that reveal_all_mines reveals all unflagged mines and only unflagged mines
 * 
 * Author: Arnav
 */
void test_reveal_all_mines(void) {
    set_difficulty(0);
    clear_board();
    board[0][0] = 9;
    board[1][1] = 9;
    state[0][0] = 2;

    reveal_all_mines();

    CU_ASSERT_EQUAL(state[0][0], 2);
    CU_ASSERT_EQUAL(state[1][1], 1);
    CU_ASSERT_EQUAL(state[2][2], 0);
}

/**
 * CUnit suite initialization callback
 * 
 * Returns: 0 on success
 * 
 * Author: Arnav
 */
int init_suite(void) {
    return 0;
}

/**
 * CUnit suite cleanup callback
 * 
 * Returns: 0 on success
 * 
 * Author: Arnav
 */
int clean_suite(void) {
    return 0;
}

/**
 * Registers and runs all CUnit game logic tests in verbose mode
 * 
 * Returns: CUnit error code (CUE_SUCCESS if no registry/runner errors occurred)
 * 
 * Author: Arnav
 */
int main() {
    if (CU_initialize_registry() != CUE_SUCCESS) {
        return CU_get_error();
    }

    CU_pSuite suite = CU_add_suite("GameLogicSuite", init_suite, clean_suite);
    if (suite == NULL) {
        CU_cleanup_registry();
        return CU_get_error();
    }
    CU_add_test(suite, "set_difficulty", test_set_difficulty);
    CU_add_test(suite, "clear_board", test_clear_board);
    CU_add_test(suite, "count_adjacent (mines)", test_count_adjacent_mines);
    CU_add_test(suite, "count_adjacent (flags)", test_count_adjacent_flags);
    CU_add_test(suite, "count_adjacent_loop", test_count_adjacent_loop);
    CU_add_test(suite, "reveal_neighbours", test_reveal_neighbours);
    CU_add_test(suite, "flags", test_action_flags);
    CU_add_test(suite, "reveal mine", test_action_reveal_mine);
    CU_add_test(suite, "clear valid", test_action_clear_valid);
    CU_add_test(suite, "clear wrong flag", test_action_clear_wrong);
    CU_add_test(suite, "check_win", test_check_win);
    CU_add_test(suite, "reveal_all_mines", test_reveal_all_mines);
    
    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();

    CU_cleanup_registry();
    return CU_get_error();
}