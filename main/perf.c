// External print utilties from dtekv-lib.c
extern void print(char *s);
extern void print_dec(unsigned int x);

// External UI and game functions being benchmarked
extern void draw_rect(int x, int y, int width, int height, int color);
extern void start_screen();
extern void end_screen(int won, int difficulty, int final_time, int flags_used, int revealed_safe);
extern void set_difficulty(int mode);
extern void clear_board(void);
extern void set_mines(void);
extern void count_adjacent_loop(void);
extern void draw_board(void);
extern void action(int new_state, int x, int y);
extern void update_board(void);
extern void check_win(void);

// External game state variables
extern unsigned int seed;
extern int flags;

/**
 * Resets all RISC-V hardware performance counters to 0
 * 
 * Author: Arnav
 */
void clear(){
    asm volatile ("csrw mcycle, x0");
    asm volatile ("csrw minstret, x0");
    asm volatile ("csrw mhpmcounter3, x0");
    asm volatile ("csrw mhpmcounter4, x0");
    asm volatile ("csrw mhpmcounter5, x0");
    asm volatile ("csrw mhpmcounter6, x0");
    asm volatile ("csrw mhpmcounter7, x0");
    asm volatile ("csrw mhpmcounter8, x0");
    asm volatile ("csrw mhpmcounter9, x0");
}

/**
 * Reads all RISC-V hardware performance counters and prints the metrics to the console
 * 
 * Author: Arnav
 */
void read(){
    unsigned int cycles, instructions, memory_instructions;
    unsigned int ic_miss, dc_miss, ic_stall;
    unsigned int dc_stall, hazard_stall, alu_stall;

    
    asm volatile("csrr %0, mcycle" : "=r"(cycles));
    asm volatile("csrr %0, minstret" : "=r"(instructions));
    asm volatile("csrr %0, mhpmcounter3" : "=r"(memory_instructions));
    asm volatile("csrr %0, mhpmcounter4" : "=r"(ic_miss));
    asm volatile("csrr %0, mhpmcounter5" : "=r"(dc_miss));
    asm volatile("csrr %0, mhpmcounter6" : "=r"(ic_stall));
    asm volatile("csrr %0, mhpmcounter7" : "=r"(dc_stall));
    asm volatile("csrr %0, mhpmcounter8" : "=r"(hazard_stall));
    asm volatile("csrr %0, mhpmcounter9" : "=r"(alu_stall));
    print("\n");
    print("mcycle: ");
    print_dec(cycles);
    print("\n");

    print("minstret: ");
    print_dec(instructions);
    print("\n");

    print("Memory instructions: ");
    print_dec(memory_instructions);
    print("\n");
    
    print("I-cache miss: ");
    print_dec(ic_miss);
    print("\n");

    print("D-cache miss: ");
    print_dec(dc_miss);
    print("\n");

    print("I-cache stall: ");
    print_dec(ic_stall);
    print("\n");

    print("D-cache stall: ");
    print_dec(dc_stall);
    print("\n");

    print("Data hazard stall: ");
    print_dec(hazard_stall);
    print("\n");

    print("ALU stall: ");
    print_dec(alu_stall);
    print("\n");
}

/**
 * Runs hardware performance benchmarks across start-end screens, board initialization,
 * display rendering, and gameplay actions for all three difficulty modes
 * 
 * Returns: 0 (never exits program because of infinite loop)
 * 
 * Author: Arnav
 */
int main_2(void) {
    char *modes[3] = {"Easy", "Normal", "Hard"};

    // Benchmark start and end screen rendering
    set_difficulty(0);
    clear();
    start_screen();
    end_screen(1, 0, 39, 5, 23);
    read();
    print("start screen + end screen");

    // Benchmark board setup, display rendering, and gameplay action per difficulty
    for (int mode = 0; mode < 3; mode++){
        print("\n-----");
        print("Difficulty:");
        print(modes[mode]);
        print("\n-----\n");

        seed = 1234567891;
        set_difficulty(mode);
        clear_board();
        
        // Measure mine placement and adjacent count calculation
        clear();
        set_mines();
        count_adjacent_loop();
        read();
        print("\n-----");
        print("Board init");
        print("\n-----\n");
        
        // Benchmark filling background and initial board grid drawing
        clear();
        draw_rect(0,0,320,240,0x49);
        draw_board();
        read();
        print("\n-----");
        print("Display init");
        print("\n-----\n");
        
        // Benchmark Measure tile action, board redraw, and win check
        clear();
        action(1, 0, 0);
        update_board();
        check_win();
        read();
        print("\n-----");
        print("Gameplay");
        print("\n-----\n");
    }

    // Benchmark full screen background fill
    clear();
    draw_rect(0,0,320,240,0x49);
    read();
    while(1);
}

