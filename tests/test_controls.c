#include <CUnit/Basic.h>
#include <CUnit/CUnit.h>

extern volatile int *status;
extern volatile int *control;
extern volatile int *periodl;
extern volatile int *periodh;
extern volatile int *switches;
extern volatile int *button;

extern int cursor_x;
extern int cursor_y;
extern int old_cursor_x;
extern int old_cursor_y;
extern int elapsed_seconds;

extern void init_timer(void);
extern void reset_timer(void);
extern int update_timer(void);
extern int button_pressed(void);
extern void movement(void);
extern int get_action(void);
extern int menu_action(int *selected);

int width = 8;
int height = 8;

volatile int test_status;
volatile int test_control;
volatile int test_periodl;
volatile int test_periodh;
volatile int test_switches;
volatile int test_button;

void setup_test(void) {
    test_status = 0;
    test_control = 0;
    test_periodl = 0;
    test_periodh = 0;
    test_switches = 0;
    test_button = 0;

    status = &test_status;
    control = &test_control;
    periodl = &test_periodl;
    periodh = &test_periodh;
    switches = &test_switches;
    button = &test_button;
}

void test_init_timer(void) {
    setup_test();
    elapsed_seconds = 50;

    init_timer();

    CU_ASSERT_EQUAL(test_status, 0);
    CU_ASSERT_EQUAL(test_periodh, 0x002D);
    CU_ASSERT_EQUAL(test_periodl, 0xC6C0);
    CU_ASSERT_EQUAL(test_control, 6);
    CU_ASSERT_EQUAL(elapsed_seconds, 0);
}

void test_reset_timer(void) {
    setup_test();
    init_timer();
    elapsed_seconds = 25;

    CU_ASSERT_EQUAL(elapsed_seconds, 25);
    reset_timer();

    CU_ASSERT_EQUAL(elapsed_seconds, 0);
}

void test_update_timer(void) {
    setup_test();
    init_timer();

    for (int i = 0; i < 9; i++) {
        test_status = 1;
        CU_ASSERT_EQUAL(update_timer(), 0);
    }
    CU_ASSERT_EQUAL(elapsed_seconds, 0);

    test_status = 1;
    CU_ASSERT_EQUAL(update_timer(), 1);
    CU_ASSERT_EQUAL(elapsed_seconds, 1);
}

void test_button_click(void) {
    setup_test();
    init_timer();

    test_button = 1;
    CU_ASSERT_EQUAL(button_pressed(), 1);
    CU_ASSERT_EQUAL(button_pressed(), 0);

    test_status = 1;
    update_timer();
    CU_ASSERT_EQUAL(button_pressed(), 0);

    test_status = 1;
    update_timer();
    CU_ASSERT_EQUAL(button_pressed(), 1);
}

void test_movement(void) {
    setup_test();
    width = 8;
    height = 8;
    cursor_x = 1;
    cursor_y = 1;

    test_switches = 0b0001;
    movement();
    CU_ASSERT_EQUAL(cursor_x, 2);
    CU_ASSERT_EQUAL(old_cursor_x, 1);

    test_switches = 0b0010; 
    movement();
    CU_ASSERT_EQUAL(cursor_x, 1);

    test_switches = 0b0000; 
    movement();
    CU_ASSERT_EQUAL(cursor_y, 2);
    CU_ASSERT_EQUAL(old_cursor_y, 1);

    test_switches = 0b0011; 
    movement();
    CU_ASSERT_EQUAL(cursor_y, 1);
}

void test_movement_bounds(void) {
    setup_test();
    width = 8;
    height = 8;

    cursor_x = 0;
    cursor_y = 0;
    test_switches = 0b0011;
    movement();
    test_switches = 0b0010;
    movement();
    CU_ASSERT_EQUAL(cursor_x, 0);
    CU_ASSERT_EQUAL(cursor_y, 0);

    cursor_x = 7;
    cursor_y = 7;
    test_switches = 0b0001;
    movement();
    test_switches = 0b0000;
    movement();
    CU_ASSERT_EQUAL(cursor_x, 7);
    CU_ASSERT_EQUAL(cursor_y, 7);
}

void test_get_action(void) {
    setup_test();

    test_switches = 0b0000;
    CU_ASSERT_EQUAL(get_action(), 3);

    test_switches = 0b0100; 
    CU_ASSERT_EQUAL(get_action(), 1);

    test_switches = 0b1100; 
    CU_ASSERT_EQUAL(get_action(), 2);
}

int init_suite(void) {
    return 0;
}

int clean_suite(void) {
    return 0;
}

int main() {
    if (CU_initialize_registry() != CUE_SUCCESS) {
        return CU_get_error();
    }

    CU_pSuite suite = CU_add_suite("ControlsSuite", init_suite, clean_suite);
    if (suite == NULL) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    CU_add_test(suite, "init_timer", test_init_timer);
    CU_add_test(suite, "reset_timer", test_reset_timer);
    CU_add_test(suite, "update_timer", test_update_timer);
    CU_add_test(suite, "button_bounce", test_button_click);
    CU_add_test(suite, "movement", test_movement);
    CU_add_test(suite, "movement_bounds", test_movement_bounds);
    CU_add_test(suite, "get_action", test_get_action);

    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();

    CU_cleanup_registry();
    return CU_get_error();
}