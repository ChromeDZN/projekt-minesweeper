# projekt-minesweeper

Run Minesweeper: 
Run "make" in the main folder, then run "jtagconfig" and finally "dtekv-run main.bin". If jtagconfig or dtekv-run do not work, follow the guides in literature and resources on the main canvas page.

Run Performance Tests:
rename the main function in main/run.c to anything else and rename main_2() in main/perf.c to main() then follow instructions for "Run Minesweeper".

Run Tests:
From the project directory, type "tests/test_controls" for running the controls tests, and "tests/test_game" to run game tests.