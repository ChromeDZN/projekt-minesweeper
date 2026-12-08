// Memory mapped register for vga screen buffer on dtekv board
static volatile char * const vga_screen_buffer = (volatile char*) 0x08000000;
// Array containing binary represantations for all ascii characters in 8 by 8 pixel format
extern char font8x8_basic[128][8];

extern int height;
extern int width;
extern int mines;
extern int board[16][16];
extern int state[16][16];
#define tile_size 11


/**
 * Draws a single pixel of specified color
 * 
 * x: x coordinate of pixel on vga screen buffer
 * y: y coordinate of pixel on vga screen buffer
 * color: 8 bit rgb color code
 * 
 * Author: Yassin & Arnav
 */
void draw_pixel(int x, int y, int color){
     if (x < 0 || x >= 320 || y < 0 || y >= 240) return;
    vga_screen_buffer[y*320 + x] = color;
    // *vga_screen_buffer = color;
}

/**
 * Draws the entire game board grid in the middle of the screen
 * 
 * Author: Yassin
 */
void draw_board() {
    int board_length = width*tile_size;

    int padding_x =(320 - board_length)/2; 
    int padding_y =(240 - board_length)/2; 

    for(int i = padding_x; i < (board_length + padding_x + 1); i++) {
        for (int j = padding_y; j < (board_length+padding_y+1); j++)
        {
            if((i - padding_x) % tile_size == 0 || (j - padding_y) % tile_size == 0) {
                draw_pixel(i,j,0x00); // Tile border pixel
            } else {
                draw_pixel(i,j,0x92); // Tile pixel
            }

            if(i == (board_length + padding_x)) {
                draw_pixel(i,j,0x00); // Tile border pixel
            }

            if(j == (board_length+padding_y)) {
                draw_pixel(i,j,0x00); // Tile border pixel
            }
        }
    }
}

/**
 * Draws a rectangle at specified coordinates with specified lengths and color
 * 
 * x: x coordinate of the top left most pixel
 * y: y coordinate of the top left most pixel
 * width: width of rectangle in pixels
 * height: height of rectangle in pixels
 * color: 8 bit rgb color code
 * 
 * Author: Arnav
 */
void draw_rect(int x, int y, int width, int height, int color){
    for (int dy = 0; dy<height; dy++){
        for (int dx = 0; dx<width; dx++){
            draw_pixel(x+dx,y+dy, color);
        }
    }
}

/**
 * Draws a specified character at a coordinate with specified color and size
 * 
 * c: The ascii code for character to be drawn
 * x: x coordinate of 8 by 8 grid of character
 * y: y coordinate of 8 by 8 grid of character 
 * color: 8 bit rgb color code
 * size: font size of character
 * 
 * Author: Arnav
 */
void draw_char_size(char c, int x, int y, int color, int size){
    for (int i = 0; i < 8; i++ ) {
        char line = font8x8_basic[(int)c][i];
        for (int j = 0; j < 8; j++ ) {
            int bit = 1 & line >> j;
            if (bit) {
                draw_rect(x+j*size, y+i*size, size, size, color);
            }
        }

    }
}

/**
 * Finds a tiles corresponding x index for the vga pixel screen
 * 
 * xIndex: Index/coordinate of a tile on the board
 * 
 * Returns: Index of a pixel on the vga buffer screen
 * 
 * Author: Yassin
 */
int find_tile_x(int xIndex) {
    int board_length = width*tile_size;
    int padding_x = (320 - board_length)/2; 
   
    int x = padding_x + 3 + (tile_size) * xIndex;

    return x;
}

/**
 * Finds a tiles corresponding y index for the vga pixel screen
 * 
 * yIndex: Index/coordinate of a tile on the board
 * 
 * Returns: Index of a pixel on the vga buffer screen
 * 
 * Author: Yassin
 */
int find_tile_y(int yIndex) {
    int board_length = width*tile_size;
    int padding_y = (240 - board_length)/2; 

    int y = padding_y + 3 + (tile_size) * yIndex;

    return y;
}

/**
 * Gets the predetermined color of numbers (and tiles)
 * 
 * c: The number (or tile state) that is about to be drawn
 * 
 * Returns: 8 bit color code of number or tile that is about to be drawn, in binary or hexadecimal
 */
int get_color(char c) {
    switch (c) {
        case '0': return 0x49;
        case '1': return 0b01010111;
        case '2': return 0b00011100;
        case '3': return 0b11101001;
        case '4': return 0b11001111;
        case '5': return 0b11110000;
        case '6': return 0b00011111;
        case '7': return 0b11111100;
        case 0: return 0x92;
        case 1: return 0x49;
        case 2: return 0x92;
        default:  return 0b11111111;
    }
}

/**
 * Fills a tile on the board with specified color (draws a colored square)
 * 
 * xIndex: Index/coordinate in x dimension of a tile on the board
 * yIndex: Index/coordinate in y dimension of a tile on the board
 * color: 8 bit color code
 * 
 * Author: Arnav, Yassin (Yassin added the ability to make borders, the if statement)
 */
void fill_tile(int xIndex, int yIndex, int color, int fill){
    int board_length = width*tile_size;
    int padding_y = (240 - board_length)/2;
    int padding_x = (320 - board_length)/2;
    int x = padding_x + (tile_size) * xIndex;
    int y = padding_y + (tile_size) * yIndex;
    for (int dy = 1; dy < tile_size; dy++){
        for (int dx = 1; dx<tile_size; dx++){
            if (fill)
            {
                draw_pixel(x+dx, y+dy, color);
            } else if (dy == 1 || dy == (tile_size - 1) || dx == 1 || dx == (tile_size - 1)) {
                draw_pixel(x+dx, y+dy, color);
            }
        }
    }
}

/**
 * Updates the appearance of the board, draws the entire board based on states and board
 * 
 * Author: Arnav
 */
void update_board(void){
    for (int y=0; y<height; y++){
        for (int x=0; x<width; x++){
            if (state[y][x]==0){ // hidden tile
                fill_tile(x, y, 0x92, 1);
            }
            else if (state[y][x]==1){
                if (board[y][x]==9){ // revealed mine tile
                    fill_tile(x, y, 0b11100000, 1);
                    draw_char_size('*', find_tile_x(x), find_tile_y(y), 0x00, 1);
                }
                else{ // revealed tile
                    fill_tile(x, y, 0x49, 1);
                    if (board[y][x] > 0){
                        char number = '0' + board[y][x];
                        draw_char_size(number, find_tile_x(x), find_tile_y(y), get_color(number), 1);
                    }
                }
            } else { // flagged tile
                draw_char_size('f', find_tile_x(x), find_tile_y(y), 0xFF, 1);
            } 
        }
    }
}

/**
 * Draws a string
 * 
 * s[]: array of chars, string
 * x: x coordinate of 8 by 8 grid of character
 * y: y coordinate of 8 by 8 grid of character 
 * color: 8 bit rgb color code
 * size: font size of characters in string
 * 
 * Author: Arnav
 */
void draw_string(char s[], int x, int y, int color, int size){
    for (int i=0; s[i]!='\0'; i++){
        draw_char_size(s[i], x+i*8*size, y, color, size);
    }
}

/**
 * Draws a border on a menu button by drawing 4 small rectangles around it
 * 
 * x: x coordinate of top left most pixel on vga screen buffer
 * y: y coordinate of top left most pixel on vga screen buffer
 * w: width of the border
 * h: height of the border
 * selected: bool on if the button is selected or not, changes color of border to yellow
 * 
 * Author: Arnav
 */
void draw_button_border(int x, int y, int w, int h, int selected) {
    int border = selected ? 0xFC : 0x92;

    draw_rect(x + 2, y, w - 4, 2, border);         
    draw_rect(x + 2, y + h - 2, w - 4, 2, border); 
    draw_rect(x, y + 2, 2, h - 4, border);        
    draw_rect(x + w - 2, y + 2, 2, h - 4, border); 
}

/**
 * Draws a button with text in the middle
 * 
 * x: x coordinate of top left most pixel on vga screen buffer
 * y: y coordinate of top left most pixel on vga screen buffer
 * w: width of the button
 * h: height of the button
 * selected: bool on if the button is selected, passed on to draw_button_border
 * label[]: text that goes on the button
 * text_x: x coordinate of the text inside the button
 * 
 * Author: Arnav
 */
void draw_button(int x, int y, int w, int h, int selected, char label[], int text_x) {
    draw_button_border(x, y, w, h, selected);
    draw_rect(x + 2, y + 2, w - 4, h - 4, 0x00);
    draw_rect(x + 3, y + 3, w - 6, h - 6, 0x49);

    draw_string(label, text_x, y + 6, 0xFF, 2);
}

/**
 * Redraws the arrow and the borders of the buttons on the main menu screen 
 * 
 * Author: Arnav
 */
void update_start_menu(int selected) {

    draw_button_border(100, 84,  120, 28, selected == 0);
    draw_button_border(100, 120, 120, 28, selected == 1);
    draw_button_border(100, 156, 120, 28, selected == 2);

    // Yassin wrote this (draws the arrow and fills over the other arrow positions):
    for (int i = 0; i < 3; i++)
    {
        int arrow_y = 84 + i * 36 + 6;
        if (i == selected) {
            draw_char_size('>', 76, arrow_y, 0xFC, 2);
        } else {
            draw_char_size('>', 76, arrow_y, 0x49, 2);
        }
    }
    
}

/**
 * Draws the entire start screen 
 * 
 * Author: Arnav
 */
void start_screen(){
    draw_rect(0,0,320,240,0x49); // background
    
    draw_rect(0, 0, 320, 3, 0xFF);
    draw_rect(0, 237, 320, 3, 0xFF);
    draw_rect(317, 0, 3, 240, 0xFF);
    draw_rect(0, 0, 3, 240, 0xFF);

    draw_rect(9, 9, 302, 3, 0x92);
    draw_rect(9, 9, 3, 222, 0x92);
    draw_rect(9, 228, 302, 3, 0x92);
    draw_rect(308, 9, 3, 222, 0x92);

    draw_string("MINESWEEPER", 30, 30, 0b11110000, 3);
    draw_string("MINESWEEPER", 28, 28, 0xFC, 3);
    // draw_string("SELECT DIFFICULTY", 92, 62, 0xFF, 1);
    draw_rect(22, 64, 276, 2, 0xFC);

    draw_button(100, 84,  120, 28, 1, "EASY",   128);
    draw_button(100, 120, 120, 28, 0, "NORMAL", 112);
    draw_button(100, 156, 120, 28, 0, "HARD",   128);

    update_start_menu(0);
}

/**
 * Draws out end message at the top of the screen before end screen
 * 
 * won: bool on if user won or not
 * 
 * Author: Arnav
 */
void board_end_banner(int won) {
    draw_rect(0, 0, 320, 28, 0x49);

    if (won) {
        draw_string("YOU WIN!", 98, 10, 0x00, 2);
        draw_string("YOU WIN!", 96, 8, 0b00011100, 2);
    } else {
        draw_string("GAME OVER", 90, 10, 0x00, 2);
        draw_string("GAME OVER", 88, 8, 0b11100000, 2);
    }
}

/**
 * Draws the end screen with statistics and info about the round
 * 
 * won: bool on if user won or not
 * difficulty: difficulty state, 0-2
 * final_time: time when the game ended
 * flags_used: amount of flags put down
 * revealed_safe: amount of tiles revealed that were not mines
 * 
 * Author: Arnav
 */
void end_screen(int won, int difficulty, int final_time, int flags_used, int revealed_safe) {
    int accent;
    if (won){
        accent = 0b00011100;
    } else {
        accent = 0b11100000;
    }
    int total_safe = width * height - mines;
    if (flags_used > 99) flags_used = 99;
    draw_rect(0,0,320,240,0x49); // background
    
    draw_rect(0, 0, 320, 3, 0xFF);
    draw_rect(0, 237, 320, 3, 0xFF);
    draw_rect(317, 0, 3, 240, 0xFF);
    draw_rect(0, 0, 3, 240, 0xFF);

    draw_rect(9, 9, 302, 3, 0x92);
    draw_rect(9, 9, 3, 222, 0x92);
    draw_rect(9, 228, 302, 3, 0x92);
    draw_rect(308, 9, 3, 222, 0x92);
   
    if (won) {
        draw_string("YOU WIN!", 66, 26, 0x00, 3);
        draw_string("YOU WIN!", 64, 24, accent, 3);
    } else {
        draw_string("GAME OVER", 54, 26, 0x00, 3);
        draw_string("GAME OVER", 52, 24, accent, 3);
    }
    draw_rect(22, 56, 276, 2, accent);
    draw_rect(30, 68, 260, 104, 0x92);
    draw_rect(32, 70, 256, 100, 0x00);
    draw_rect(33, 71, 254, 98, 0x49);

    //Difficulty
    if (difficulty == 0) {
        draw_string("MODE:     EASY", 48, 78, 0xFC, 2);
    } else if (difficulty == 1) {
        draw_string("MODE:   NORMAL", 48, 78, 0xFC, 2);
    } else {
        draw_string("MODE:     HARD", 48, 78, 0xFC, 2);
    }

    // Time
    static char time_str[] = "TIME:     000S";
    time_str[10] = '0' + (final_time / 100) % 10;
    time_str[11] = '0' + (final_time / 10) % 10;
    time_str[12] = '0' + final_time % 10;
    draw_string(time_str, 48, 100, 0xFF, 2);

    // Flags and mines
    static char flag_str[] = "FLAGS:   00/00";
    flag_str[9]  = '0' + (flags_used / 10) % 10;
    flag_str[10] = '0' + flags_used % 10;
    flag_str[12] = '0' + (mines / 10) % 10;
    flag_str[13] = '0' + mines % 10;
    draw_string(flag_str, 48, 122, 0xFF, 2);

    // safe tiles
    static char safe_str[] = "SAFE:  000/000";
    safe_str[7]  = '0' + (revealed_safe / 100) % 10;
    safe_str[8]  = '0' + (revealed_safe / 10) % 10;
    safe_str[9]  = '0' + revealed_safe % 10;
    safe_str[11] = '0' + (total_safe / 100) % 10;
    safe_str[12] = '0' + (total_safe / 10) % 10;
    safe_str[13] = '0' + total_safe % 10;
    draw_string(safe_str, 48, 144, 0xFF, 2);
    draw_button(64, 186, 192, 28, 1, "PLAY AGAIN", 80);
    draw_char_size('>', 40, 192, 0xFC, 2);
}