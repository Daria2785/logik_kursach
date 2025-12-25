#include "headers.h"
#include <stdlib.h>
#include <time.h>

void print_maze(int maze[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    printf("\n");
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            switch (maze[i][j]) {
            case WALL:      printf("#"); break;
            case EMPTY:     printf(" "); break;
            case START:     printf("S"); break;
            case FINISH:    printf("F"); break;
            case PATH:      printf("*"); break;
            case VISITED:   printf("."); break;
            default:        printf("?"); break;
            }
        }
        printf("\n");
    }
    printf("\nУсловные обозначения: S - старт, F - финиш, * - путь, . - посещенная ячейка, # - стена\n");
}

void generate_random_maze(int maze[MAX_HEIGHT][MAX_WIDTH], int height, int width, float wall_probability) {
    srand((unsigned int)time(NULL));
    if (height < 4 || width < 4) {
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (i == 0 || i == height - 1 || j == 0 || j == width - 1) {
                    maze[i][j] = WALL;
                }
                else {
                    maze[i][j] = EMPTY;
                }
            }
        }
        return;
    }
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            maze[i][j] = WALL;
        }
    }
    Point stack[MAX_HEIGHT * MAX_WIDTH];
    int stack_size = 0;
    int start_x = 1;
    int start_y = 1;
    if (start_x >= height - 1) start_x = height - 2;
    if (start_y >= width - 1) start_y = width - 2;
    if (start_x <= 0) start_x = 1;
    if (start_y <= 0) start_y = 1;
    Point start_point;
    start_point.x = start_x;
    start_point.y = start_y;
    stack[stack_size++] = start_point;
    maze[start_x][start_y] = EMPTY;
    int dx4[4] = { 0, 2, 0, -2 };
    int dy4[4] = { 2, 0, -2, 0 };
    int directions[4] = { 0, 1, 2, 3 };
    while (stack_size > 0) {
        Point current = stack[stack_size - 1];
        for (int i = 0; i < 4; i++) {
            int swap_with = rand() % 4;
            int temp = directions[i];
            directions[i] = directions[swap_with];
            directions[swap_with] = temp;
        }
        bool found = false;
        for (int d = 0; d < 4; d++) {
            int dir = directions[d];
            int new_x = current.x + dx4[dir];
            int new_y = current.y + dy4[dir];
            if (new_x > 0 && new_x < height - 1 && new_y > 0 && new_y < width - 1) {
                if (maze[new_x][new_y] == WALL) {
                    int mid_x = current.x + dx4[dir] / 2;
                    int mid_y = current.y + dy4[dir] / 2;
                    maze[mid_x][mid_y] = EMPTY;
                    maze[new_x][new_y] = EMPTY;
                    Point new_point;
                    new_point.x = new_x;
                    new_point.y = new_y;
                    stack[stack_size++] = new_point;
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            stack_size--;
        }
    }
    for (int i = 0; i < height; i++) {
        maze[i][0] = WALL;
        maze[i][width - 1] = WALL;
    }
    for (int j = 0; j < width; j++) {
        maze[0][j] = WALL;
        maze[height - 1][j] = WALL;
    }
    for (int i = 1; i < height - 1; i++) {
        for (int j = 1; j < width - 1; j++) {
            if (maze[i][j] == EMPTY) {
                int free_neighbors = 0;
                if (maze[i - 1][j] == EMPTY) free_neighbors++;
                if (maze[i + 1][j] == EMPTY) free_neighbors++;
                if (maze[i][j - 1] == EMPTY) free_neighbors++;
                if (maze[i][j + 1] == EMPTY) free_neighbors++;
                if (free_neighbors == 0) {
                    if (i > 1) maze[i - 1][j] = EMPTY;
                    else if (i < height - 2) maze[i + 1][j] = EMPTY;
                    else if (j > 1) maze[i][j - 1] = EMPTY;
                    else if (j < width - 2) maze[i][j + 1] = EMPTY;
                }
            }
        }
    }
    if (height > 2 && width > 2) {
        if (maze[1][1] == WALL) {
            maze[1][1] = EMPTY;
            if (maze[2][1] == EMPTY) maze[2][1] = EMPTY;
            else if (maze[1][2] == EMPTY) maze[1][2] = EMPTY;
        }
        int finish_x = height - 2;
        int finish_y = width - 2;
        if (maze[finish_x][finish_y] == WALL) {
            maze[finish_x][finish_y] = EMPTY;
            if (finish_x > 1 && maze[finish_x - 1][finish_y] == EMPTY) {
            }
            else if (finish_x < height - 2 && maze[finish_x + 1][finish_y] == EMPTY) {
            }
            else if (finish_y > 1 && maze[finish_x][finish_y - 1] == EMPTY) {
            }
            else if (finish_y < width - 2 && maze[finish_x][finish_y + 1] == EMPTY) {
            }
            else {
                if (finish_x > 1) maze[finish_x - 1][finish_y] = EMPTY;
                else if (finish_x < height - 2) maze[finish_x + 1][finish_y] = EMPTY;
                else if (finish_y > 1) maze[finish_x][finish_y - 1] = EMPTY;
                else if (finish_y < width - 2) maze[finish_x][finish_y + 1] = EMPTY;
            }
        }
    }
    for (int i = 1; i < height - 1; i++) {
        for (int j = 1; j < width - 1; j++) {
            if (maze[i][j] == WALL) {
                int wall_neighbors = 0;
                if (maze[i - 1][j] == WALL) wall_neighbors++;
                if (maze[i + 1][j] == WALL) wall_neighbors++;
                if (maze[i][j - 1] == WALL) wall_neighbors++;
                if (maze[i][j + 1] == WALL) wall_neighbors++;
                if (wall_neighbors == 4) {
                    maze[i][j] = EMPTY;
                }
            }
        }
    }
}
int load_test_maze(int maze[MAX_HEIGHT][MAX_WIDTH], int choice) {
    int test1[10][10] = {
        {1,1,1,1,1,1,1,1,1,1},
        {1,2,0,0,1,0,0,0,0,1},
        {1,0,1,0,1,0,1,1,0,1},
        {1,0,1,0,0,0,0,1,0,1},
        {1,0,1,1,1,1,0,1,0,1},
        {1,0,0,0,0,1,0,0,0,1},
        {1,0,1,1,0,1,0,1,1,1},
        {1,0,0,1,0,0,0,1,0,1},
        {1,0,0,0,0,1,0,0,3,1},
        {1,1,1,1,1,1,1,1,1,1}
    };
    int test2[15][15] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,2,0,0,0,1,0,0,0,1,0,0,0,0,1},
        {1,0,1,1,0,1,0,1,0,1,0,1,1,0,1},
        {1,0,1,0,0,0,0,1,0,0,0,1,0,0,1},
        {1,0,1,0,1,1,1,1,1,1,0,1,0,1,1},
        {1,0,0,0,0,1,0,0,0,1,0,0,0,0,1},
        {1,1,1,1,0,1,0,1,0,1,1,1,1,0,1},
        {1,0,0,0,0,0,0,1,0,0,0,0,0,0,1},
        {1,0,1,1,1,1,1,1,0,1,1,1,1,0,1},
        {1,0,0,0,0,0,0,0,0,1,0,0,0,0,1},
        {1,0,1,1,1,1,0,1,1,1,0,1,1,1,1},
        {1,0,1,0,0,0,0,1,0,0,0,1,0,0,1},
        {1,0,1,0,1,1,1,1,0,1,1,1,0,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,3,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };
    int test3[20][20] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,2,0,0,0,1,0,0,0,1,0,0,0,0,1,0,0,0,0,1},
        {1,0,1,1,0,1,0,1,0,1,0,1,1,0,1,0,1,1,0,1},
        {1,0,1,0,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,1},
        {1,0,1,0,1,1,1,1,1,1,0,1,0,1,1,0,1,0,1,1},
        {1,0,0,0,0,1,0,0,0,1,0,0,0,0,1,0,0,0,0,1},
        {1,1,1,1,0,1,0,1,0,1,1,1,1,0,1,1,1,1,0,1},
        {1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,0,1},
        {1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,1},
        {1,0,1,1,1,1,0,1,1,1,0,1,1,1,1,1,0,1,0,1},
        {1,0,1,0,0,0,0,1,0,0,0,1,0,0,0,1,0,1,0,1},
        {1,0,1,0,1,1,1,1,0,1,1,1,0,1,0,1,0,1,1,1},
        {1,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1},
        {1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };
    int size;
    switch (choice) {
    case 1:
        size = 10;
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                maze[i][j] = test1[i][j];
            }
        }
        break;
    case 2:
        size = 15;
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                maze[i][j] = test2[i][j];
            }
        }
        break;
    case 3:
        size = 20;
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                maze[i][j] = test3[i][j];
            }
        }
        break;
    default:
        printf("Ошибка: неверный выбор лабиринта!\n");
        return 0;
    }
    printf("Загружен тестовый лабиринт %dx%d\n", size, size);
    return 1;
}

void clear_path_marks(int maze[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (maze[i][j] == PATH || maze[i][j] == VISITED) {
                maze[i][j] = EMPTY;
            }
        }
    }
}