#include <ncurses.h>
#include <stdio.h>

#define ROWS 25
#define COLS 80
#define DELAY_STEP 50
#define DELAY_MIN 50
#define DELAY_MAX 1000
#define DELAY_INIT 300
#define ALIVE '*'

// пропускаем переносы строк, читаем '1' как живую клетку
int read_field(int field[ROWS][COLS]) {
    int ok = 1;
    for (int i = 0; i < ROWS && ok; i++) {
        for (int j = 0; j < COLS && ok; j++) {
            int ch = getchar();
            while (ch == '\n' || ch == '\r') {
                ch = getchar();
            }
            if (ch == EOF) {
                ok = 0;
            } else {
                field[i][j] = (ch == '1') ? 1 : 0;
            }
        }
    }
    return ok;
}

// тороидальный подсчет соседей
int count_neighbors(int field[ROWS][COLS], int row, int col) {
    int count = 0;
    for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
            if (di != 0 || dj != 0) {
                int ni = (row + di + ROWS) % ROWS;
                int nj = (col + dj + COLS) % COLS;
                count += field[ni][nj];
            }
        }
    }
    return count;
}

// правила Game of Life: 3 соседа — рождение, 2-3 — выживание
void update_field(int current[ROWS][COLS], int next[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int n = count_neighbors(current, i, j);
            next[i][j] = (n == 3 || (n == 2 && current[i][j])) ? 1 : 0;
        }
    }
}

void copy_field(int dest[ROWS][COLS], int src[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            dest[i][j] = src[i][j];
        }
    }
}

void draw_field(int field[ROWS][COLS], int delay) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            mvaddch(i, j, field[i][j] ? ALIVE : ' ');
        }
    }
    mvprintw(ROWS, 0, "Speed: %dms | A-faster Z-slower Space-quit", delay);
    clrtoeol();
    refresh();
}

// возвращает 1 если игра продолжается, 0 если выход
int handle_input(int *delay) {
    int ch = getch();
    int running = 1;
    if (ch == 'a' || ch == 'A') {
        if (*delay > DELAY_MIN) {
            *delay -= DELAY_STEP;
        }
    } else if (ch == 'z' || ch == 'Z') {
        if (*delay < DELAY_MAX) {
            *delay += DELAY_STEP;
        }
    } else if (ch == ' ') {
        running = 0;
    }
    return running;
}

void init_ncurses(void) {
    initscr();
    noecho();
    cbreak();
    curs_set(0);
}

int game_loop(int field[ROWS][COLS]) {
    int delay = DELAY_INIT;
    int next[ROWS][COLS];
    int running = 1;
    init_ncurses();
    while (running) {
        draw_field(field, delay);
        timeout(delay);
        running = handle_input(&delay);
        if (running) {
            update_field(field, next);
            copy_field(field, next);
        }
    }
    endwin();
    return 0;
}

int main(void) {
    int field[ROWS][COLS];
    int result = 1;
    if (read_field(field)) {
        if (freopen("/dev/tty", "r", stdin) != NULL) {
            result = game_loop(field);
        }
    }
    return result;
}
