
#define MAX_W 16
#define MAX_H 16

int board[MAX_H][MAX_W];
// Stores either numbers depicting the number of mines
// in adjacent squares, or stores '9' if it is a mine.

int state[MAX_H][MAX_W];
// Stores 0 if hidden, 1 if revealed, and 2 if flagged 

int width;
int height;
int mines;
int game_state;
extern int flags;
// int cursor_x = 0;
// int cursor_y = 0;
// int switch2 = 0;
// // 00 = movement
// // 01 = movement
// // 10 = reveal
// // 11 = flag


// EASY = 0
// MEDIUM = 1
// HARD = 2

void set_difficulty(int mode)
{
    if (mode == 0) {
        width = 8;
        height = 8;
        mines = 10;
    } else if (mode == 1) {
        width = 12;
        height = 12;
        mines = 25;
    } else {
        width = 16;
        height = 16;
        mines = 40;
    }
}

void clear_board(void) {
    for (int x = 0; x<MAX_W; x++){
        for (int y = 0; y<MAX_H; y++){
            board[y][x] = 0;
            state[y][x] = 0;
        }
    }
    game_state = 0;
}

unsigned int seed = 1234567891;
// Random number generator using a seed and George Marsaglias XOR shift to generate a long sequence of pseudo random numbers
unsigned int random_number(void) {
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return seed;
}

void set_mines(void) {
    int place_mines = mines;
    while(place_mines > 0) {
        int x = random_number() % width;
        int y = random_number() % height;
        
        if (board[y][x] == 0) {
            board[y][x] = 9;
            place_mines--;
        }
    }
}

int count_adjacent(int xIndex, int yIndex, int searchMines){
    int count = 0;
    
    for (int dx=-1; dx<=1; dx++){
        for (int dy=-1; dy<=1; dy++){
            int new_x = xIndex+dx;
            int new_y = yIndex + dy;
            if (dx == 0 && dy == 0){
                continue;
            }
            if (new_x < 0 || new_x >= width || new_y < 0 || new_y >= height){
                continue;
            }
            if (board[new_y][new_x]==9 && searchMines){
                count++;
            }  else if (!searchMines && state[new_y][new_x] == 2)
            {
                count++;
            }
            
        }
    }    

    return count;
}

void count_adjacent_loop(void) {
    for (int x = 0; x<width; x++){
        for (int y = 0; y<height; y++){
            if (board[y][x] == 9){
                continue;
            }
            int count = count_adjacent(x, y, 1);
                        
            board[y][x] = count;
        }
    }
}

void move_cursor(int x, int y, int dx, int dy){
    int new_x = x + dx;
    int new_y = y + dy;
    if (new_x >= 0 && new_x < width && new_y >= 0 && new_y < height) {
        
    }
}
void reveal_neighbours(int x, int y){
    if(x < 0 || x >= width || y < 0 || y >= height){
        return;
    }
    if(state[y][x] != 0){
        return;
    }
    if(board[y][x] == 9){
        return;
    }

    state[y][x] = 1;
    if (board[y][x] == 0){
        for (int dx = -1; dx<=1; dx++){
            for (int dy = -1; dy<=1; dy++){
                if(dx==0 && dy == 0){
                    continue;
                }
                reveal_neighbours(x+dx, y+dy);
            }
        }
    }
 }

void action(int new_state, int x, int y) {
    int current_state = state[y][x];
    int tile_number = board[y][x];
    if (new_state == 1 && current_state != 2) {
        if (current_state == 0 && tile_number == 0) {
            reveal_neighbours(x, y);
        }
        else if (tile_number==9) {
            game_state = 1;
        } else if (current_state == 1 && tile_number == count_adjacent(x,y,0)) {
            for (int dx = -1; dx<=1; dx++){
                for (int dy = -1; dy<=1; dy++){
                    if (dx == 0 && dy ==0){
                        continue;
                    }
                    int new_x = x+dx;
                    int new_y = y+dy;
                    if (new_x < 0 || new_x >= width || new_y < 0 || new_y >= height){
                        continue;
                    }
                    if(state[new_y][new_x] == 0){
                        if (board[new_y][new_x] == 9) {
                            state[new_y][new_x] = 1;
                            game_state = 1;
                        } else if (board[new_y][new_x] == 0) {
                            reveal_neighbours(new_x, new_y);
                        } else {
                            state[new_y][new_x] = 1;
                        }
                    }
                }
            }
        }
        state[y][x] = new_state; //
    } else if (new_state == 2){
        if (current_state == 0 && flags < mines){
            state[y][x] = 2;
            flags++;
        }
        else if (current_state == 2){
            state[y][x] = 0;
            flags--;
        }
    }
}

void check_win(void){
    if (game_state==1){
        return;
    } 
    int revealed = 0;
    for (int x = 0; x<width; x++){
        for (int y = 0; y<height; y++){
            if (state[y][x]==1 && board[y][x]!=9){
                revealed++;
            }
        }
    }
    if (revealed == (height*width) - mines){
        game_state = 2;
    }
}

void reveal_all_mines(void) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (board[y][x] == 9 && state[y][x] != 2) {
                state[y][x] = 1;
            }
        }
    }
}