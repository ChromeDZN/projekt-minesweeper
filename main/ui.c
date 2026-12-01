volatile char *vga_screen_buffer = (volatile char*) 0x08000000;
extern char font8x8_basic[128][8];
void draw_bg() {
    int i = 0;
    while(i < (320 * 240)) {
        vga_screen_buffer = (volatile char*) (0x08000000 + i);
        *vga_screen_buffer = 0x49;
        i++;
    }
}

extern int height;
extern int width;
extern int board[16][16];
extern int state[16][16];
#define tile_size 11

void draw_pixel(int x, int y, int color){
    vga_screen_buffer = (volatile char*) (0x08000000 + (y*320+x));
    *vga_screen_buffer = color;
}

void draw_board() {
    int board_length = width*tile_size;

    int padding_x =(320 - board_length)/2; 
    int padding_y =(240 - board_length)/2; 

    for(int i = padding_x; i < (board_length + padding_x + 1); i++) {
        for (int j = padding_y; j < (board_length+padding_y+1); j++)
        {
            /* code */
            if((i - padding_x) % tile_size == 0 || (j - padding_y) % tile_size == 0) {
                draw_pixel(i,j,0x00);
            } else {
                draw_pixel(i,j,0x92);
            }

            if(i == (board_length + padding_x)) {
                draw_pixel(i,j,0x00);
            }

            if(j == (board_length+padding_y)) {
                draw_pixel(i,j,0x00);
            }
        }
    }
}

void draw_char(char c, int x, int y, int color){
    // int font1[8] = { 0x0C, 0x0E, 0x0C, 0x0C, 0x0C, 0x0C, 0x3F, 0x00};
    for (int i = 0; i < 8; i++ ) {
        char line = font8x8_basic[(int)c][i];
        for (int j = 0; j < 8; j++ ) {
            int bit = 1 & line >> j;
            if (bit) {
                draw_pixel(x + j,y + i, color);
            }
        }

    }
}

int find_tile_x(int xIndex) {
    int board_length = width*tile_size;
    int padding_x = (320 - board_length)/2; 
   
    int x = padding_x + 3 + (tile_size) * xIndex;

    return x;
}

int find_tile_y(int yIndex) {
    int board_length = width*tile_size;
    int padding_y = (240 - board_length)/2; 

    int y = padding_y + 3 + (tile_size) * yIndex;

    return y;
}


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
        default:  return 0b11111111;
    }
}

void fill_tile(int xIndex, int yIndex, int color){
    int board_length = width*tile_size;
    int padding_y = (240 - board_length)/2;
    int padding_x = (320 - board_length)/2;
    int x = padding_x + (tile_size) * xIndex;
    int y = padding_y + (tile_size) * yIndex;
    for (int dy = 1; dy < tile_size; dy++){
        for (int dx = 1; dx<tile_size; dx++){
            draw_pixel(x+dx, y+dy, color);
        }
    }
}

void update_board(void){
    // int xpos;
    // int ypos;
    for (int y=0; y<height; y++){
        for (int x=0; x<width; x++){
            // xpos = find_tile_x(x);
            // ypos = find_tile_y(y);
            if (state[y][x]==0){
                fill_tile(x, y, 0x92);
            }
            else if (state[y][x]==1){
                // fill_tile(x, y, 0b11100000);
                if (board[y][x]==9){
                    fill_tile(x, y, 0b11100000);
                    draw_char('*', find_tile_x(x), find_tile_y(y), 0x00);
                }
                else{
                    fill_tile(x, y, 0x49);
                    if (board[y][x] > 0){
                        draw_pixel(20, 20, 0b11100000);  
                        // fill_tile(x, y, 0b00011100);
                        char number = '0' + board[y][x];
                        draw_char(number, find_tile_x(x), find_tile_y(y), 0x00);
                    }
                }
            }
        }
    }
}