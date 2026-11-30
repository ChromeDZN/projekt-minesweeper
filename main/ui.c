volatile char *vga_screen_buffer = (volatile char*) 0x08000000;

void red_screen() {
    int i = 0;
    while(i < (320 * 240)) {
        vga_screen_buffer = (volatile char*) (0x08000000 + i);
        *vga_screen_buffer = 0b11100000;
        i++;
    }
}

extern int height;
extern int width;
void draw_pixel(int x, int y, int color){
    vga_screen_buffer = (volatile char*) (0x08000000 + (y*320+x));
    *vga_screen_buffer = color;
}

void draw_board() {
    // volatile int *vga_screen_buffer = (volatile int*) 0x08000000;
    int tile_size=10;
    int board_width= width*tile_size;
    int board_height= height*tile_size;
    int padding_x =(320 - board_width)/2;
    int padding_y =(240 - board_height)/2;

    for(int i = padding_x; i < (board_width + padding_x); i++) {
        for (int j = padding_y; j < (board_height+padding_y); j++)
        {
            /* code */
            if(i % tile_size == 0 || j % tile_size == 0) {
                draw_pixel(i,j,0b11111111);
            } else {
                draw_pixel(i,j,0x49);
            }

            if(i == (board_width + padding_x - 1)) {
                draw_pixel(i,j,0b11111111);
            }

            if(j == (board_height+padding_y - 1)) {
                draw_pixel(i,j,0b11111111);
            }
        }
    }
}

