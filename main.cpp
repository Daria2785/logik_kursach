#define _CRT_SECURE_NO_WARNINGS
#include "headers.h"
#include <windows.h>
#include <locale.h>
#include <io.h>
#include <fcntl.h>

int maze[MAX_HEIGHT][MAX_WIDTH];
int height = 20, width = 20;
Point start = { 1, 1 };
Point finish = { 18, 18 };
bool path_found = false;

int safe_scan_int() {
    int value;
    char buffer[100];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return -1;
    }
    if (sscanf(buffer, "%d", &value) != 1) {
        return -1;
    }
    return value;
}

bool safe_scan_two_ints(int* a, int* b) {
    char buffer[100];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return false;
    }
    if (sscanf(buffer, "%d %d", a, b) != 2) {
        return false;
    }
    return true;
}

void set_start_finish() {
    printf("Введите координаты старта (строка столбец): ");
    while (getchar() != '\n');
    int start_x, start_y;
    if (!safe_scan_two_ints(&start_x, &start_y)) {
        printf("Ошибка: некорректный ввод! Используются значения по умолчанию (1,1).\n");
        start_x = 1;
        start_y = 1;
    }
    printf("Введите координаты финиша (строка столбец): ");
    int finish_x, finish_y;
    if (!safe_scan_two_ints(&finish_x, &finish_y)) {
        printf("Ошибка: некорректный ввод! Используются значения по умолчанию (%d,%d).\n", height - 2, width - 2);
        finish_x = height - 2;
        finish_y = width - 2;
    }
    start.x = start_x;
    start.y = start_y;
    finish.x = finish_x;
    finish.y = finish_y;
    if (start.x < 0 || start.x >= height || start.y < 0 || start.y >= width ||
        finish.x < 0 || finish.x >= height || finish.y < 0 || finish.y >= width) {
        printf("Ошибка: координаты вне границ лабиринта!\n");
        return;
    }
    if (maze[start.x][start.y] == WALL) {
        printf("Старт в стене! Делаю клетку свободной...\n");
        maze[start.x][start.y] = EMPTY;
        if (start.x > 0 && maze[start.x - 1][start.y] == WALL &&
            start.x < height - 1 && maze[start.x + 1][start.y] == WALL &&
            start.y > 0 && maze[start.x][start.y - 1] == WALL &&
            start.y < width - 1 && maze[start.x][start.y + 1] == WALL) {
            if (start.x > 1) maze[start.x - 1][start.y] = EMPTY;
            else if (start.x < height - 2) maze[start.x + 1][start.y] = EMPTY;
            else if (start.y > 1) maze[start.x][start.y - 1] = EMPTY;
            else if (start.y < width - 2) maze[start.x][start.y + 1] = EMPTY;
        }
    }
    if (maze[finish.x][finish.y] == WALL) {
        printf("Финиш в стене! Делаю клетку свободной...\n");
        maze[finish.x][finish.y] = EMPTY;
        if (finish.x > 0 && maze[finish.x - 1][finish.y] == WALL &&
            finish.x < height - 1 && maze[finish.x + 1][finish.y] == WALL &&
            finish.y > 0 && maze[finish.x][finish.y - 1] == WALL &&
            finish.y < width - 1 && maze[finish.x][finish.y + 1] == WALL) {
            if (finish.x > 1) maze[finish.x - 1][finish.y] = EMPTY;
            else if (finish.x < height - 2) maze[finish.x + 1][finish.y] = EMPTY;
            else if (finish.y > 1) maze[finish.x][finish.y - 1] = EMPTY;
            else if (finish.y < width - 2) maze[finish.x][finish.y + 1] = EMPTY;
        }
    }
    clear_path_marks(maze, height, width);
    maze[start.x][start.y] = START;
    maze[finish.x][finish.y] = FINISH;
    path_found = false;
    printf("Старт и финиш установлены успешно.\n");
}

void print_menu() {
    printf("\n=== ПРОГРАММА ПОИСКА ПУТИ В ЛАБИРИНТЕ ===\n");
    printf("Текущий размер: %dx%d, Старт: (%d,%d), Финиш: (%d,%d)\n",
        height, width, start.x, start.y, finish.x, finish.y);
    printf("1. Задать размеры лабиринта\n");
    printf("2. Загрузить тестовый лабиринт\n");
    printf("3. Сгенерировать случайный лабиринт\n");
    printf("4. Выполнить Волновой алгоритм (Ли)\n");
    printf("5. Выполнить алгоритм A*\n");
    printf("6. Очистить путь и метки\n");
    printf("7. Показать лабиринт\n");
    printf("8. Сравнить алгоритмы\n");
    printf("0. Выход\n");
    printf("Выберите действие: ");
}

int main() {
    system("chcp 866 > nul");
    SetConsoleCP(866);
    SetConsoleOutputCP(866);
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));
    int choice;
    bool running = true;
    generate_random_maze(maze, height, width, 0.25);
    maze[start.x][start.y] = START;
    maze[finish.x][finish.y] = FINISH;
    while (running) {
        print_menu();
        char input[100];
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Ошибка ввода!\n");
            continue;
        }
        if (sscanf(input, "%d", &choice) != 1) {
            printf("Ошибка: введите число от 0 до 8!\n");
            continue;
        }
        switch (choice) {
        case 1: {
            printf("Введите высоту и ширину лабиринта: ");
            int new_height, new_width;
            if (!safe_scan_two_ints(&new_height, &new_width)) {
                printf("Ошибка: некорректный ввод! Введите два числа через пробел.\n");
                break;
            }
            height = new_height;
            width = new_width;
            if (height < 4 || width < 4) {
                printf("Ошибка: заданный лабиринт слишком маленький!\n");
                printf("Минимальное значение 4x4\n");
                height = 20; width = 20;
                break;
            }
            if (height > MAX_HEIGHT || width > MAX_WIDTH) {
                printf("Ошибка: максимальный размер %dx%d\n", MAX_HEIGHT, MAX_WIDTH);
                height = 20; width = 20;
            }
            generate_random_maze(maze, height, width, 0.25);
            start.x = 1;
            start.y = 1;
            finish.x = height - 2;
            finish.y = width - 2;
            if (maze[finish.x][finish.y] == WALL) {
                for (int i = height - 2; i >= 1; i--) {
                    for (int j = width - 2; j >= 1; j--) {
                        if (maze[i][j] == EMPTY) {
                            finish.x = i;
                            finish.y = j;
                            break;
                        }
                    }
                    if (maze[finish.x][finish.y] != WALL) break;
                }
            }
            maze[start.x][start.y] = START;
            maze[finish.x][finish.y] = FINISH;
            printf("Создан лабиринт размером %dx%d\n", height, width);
            break;
        }
        case 2: {
            printf("Выберите тестовый лабиринт:\n");
            printf("1. Простой (10x10)\n");
            printf("2. Средний (15x15)\n");
            printf("3. Сложный (20x20)\n");
            int maze_choice = safe_scan_int();
            if (maze_choice < 1 || maze_choice > 3) {
                printf("Ошибка: введите число от 1 до 3!\n");
                break;
            }
            if (load_test_maze(maze, maze_choice)) {
                height = (maze_choice == 1) ? 10 : (maze_choice == 2) ? 15 : 20;
                width = height;
                for (int i = 0; i < height; i++) {
                    for (int j = 0; j < width; j++) {
                        if (maze[i][j] == START) {
                            start.x = i; start.y = j;
                        }
                        else if (maze[i][j] == FINISH) {
                            finish.x = i; finish.y = j;
                        }
                    }
                }
            }
            path_found = false;
            break;
        }
        case 3: {
            printf("\n=== ГЕНЕРАЦИЯ СЛУЧАЙНОГО ЛАБИРИНТА ===\n");
            int max_size = (MAX_HEIGHT < 100) ? MAX_HEIGHT : 100;
            if (MAX_WIDTH < max_size) max_size = MAX_WIDTH;
            int random_choice = rand() % 3;
            switch (random_choice) {
            case 0:
                height = 4 + rand() % (max_size - 3);
                width = height;
                break;
            case 1:
                height = 4 + rand() % (max_size - 3);
                width = 4 + rand() % (height - 3);
                if (width < 4) width = 4;
                break;
            case 2:
                width = 4 + rand() % (max_size - 3);
                height = 4 + rand() % (width - 3);
                if (height < 4) height = 4;
                break;
            }
            printf("Сгенерирован размер: %dx%d\n", height, width);
            generate_random_maze(maze, height, width, 0.25);
            int placement_choice = rand() % 4;
            switch (placement_choice) {
            case 0:
                start.x = 1;
                start.y = 1;
                finish.x = height - 2;
                finish.y = width - 2;
                break;
            case 1:
                start.x = height - 2;
                start.y = 1;
                finish.x = 1;
                finish.y = width - 2;
                break;
            case 2:
                start.x = height / 2;
                start.y = 1;
                finish.x = height / 2;
                finish.y = width - 2;
                break;
            case 3:
                int attempts = 0;
                do {
                    start.x = 1 + rand() % (height - 2);
                    start.y = 1 + rand() % (width - 2);
                    attempts++;
                    if (attempts > 50) break;
                } while (maze[start.x][start.y] == WALL);
                attempts = 0;
                do {
                    finish.x = 1 + rand() % (height - 2);
                    finish.y = 1 + rand() % (width - 2);
                    attempts++;
                    if (attempts > 50) break;
                } while (maze[finish.x][finish.y] == WALL ||
                    (finish.x == start.x && finish.y == start.y));
                break;
            }
            if (maze[start.x][start.y] == WALL) {
                for (int i = 1; i < height - 1; i++) {
                    for (int j = 1; j < width - 1; j++) {
                        if (maze[i][j] == EMPTY) {
                            start.x = i;
                            start.y = j;
                            break;
                        }
                    }
                    if (maze[start.x][start.y] != WALL) break;
                }
            }
            if (maze[finish.x][finish.y] == WALL ||
                (finish.x == start.x && finish.y == start.y)) {
                for (int i = height - 2; i >= 1; i--) {
                    for (int j = width - 2; j >= 1; j--) {
                        if (maze[i][j] == EMPTY && !(i == start.x && j == start.y)) {
                            finish.x = i;
                            finish.y = j;
                            break;
                        }
                    }
                    if (maze[finish.x][finish.y] != WALL &&
                        !(finish.x == start.x && finish.y == start.y)) break;
                }
            }
            if (start.x > 1 && maze[start.x - 1][start.y] == WALL &&
                start.x < height - 2 && maze[start.x + 1][start.y] == WALL &&
                start.y > 1 && maze[start.x][start.y - 1] == WALL &&
                start.y < width - 2 && maze[start.x][start.y + 1] == WALL) {
                if (start.x > 1) maze[start.x - 1][start.y] = EMPTY;
                else if (start.x < height - 2) maze[start.x + 1][start.y] = EMPTY;
                else if (start.y > 1) maze[start.x][start.y - 1] = EMPTY;
                else if (start.y < width - 2) maze[start.x][start.y + 1] = EMPTY;
            }
            if (finish.x > 1 && maze[finish.x - 1][finish.y] == WALL &&
                finish.x < height - 2 && maze[finish.x + 1][finish.y] == WALL &&
                finish.y > 1 && maze[finish.x][finish.y - 1] == WALL &&
                finish.y < width - 2 && maze[finish.x][finish.y + 1] == WALL) {
                if (finish.x > 1) maze[finish.x - 1][finish.y] = EMPTY;
                else if (finish.x < height - 2) maze[finish.x + 1][finish.y] = EMPTY;
                else if (finish.y > 1) maze[finish.x][finish.y - 1] = EMPTY;
                else if (finish.y < width - 2) maze[finish.x][finish.y + 1] = EMPTY;
            }
            clear_path_marks(maze, height, width);
            maze[start.x][start.y] = START;
            maze[finish.x][finish.y] = FINISH;
            path_found = false;
            printf("Случайный лабиринт создан!\n");
            printf("Размер: %dx%d\n", height, width);
            printf("Старт: (%d,%d), Финиш: (%d,%d)\n",
                start.x, start.y, finish.x, finish.y);
            break;
        }
        case 4: {
            int visited_count[2] = { 0, 0 };
            clear_path_marks(maze, height, width);
            maze[start.x][start.y] = START;
            maze[finish.x][finish.y] = FINISH;
            printf("\n=== WAVEFRONT ALGORITHM (LEE) ===\n");
            LARGE_INTEGER frequency, start_time, end_time;
            QueryPerformanceFrequency(&frequency);
            QueryPerformanceCounter(&start_time);
            path_found = wavefront_algorithm(maze, height, width, start, finish, visited_count);
            QueryPerformanceCounter(&end_time);
            double time_elapsed = (double)(end_time.QuadPart - start_time.QuadPart) / frequency.QuadPart;
            if (path_found) {
                printf("Path found! Length: %d steps\n", visited_count[1]);
                printf("Cells visited: %d\n", visited_count[0]);
            }
            else {
                printf("Path not found!\n");
            }
            printf("Time: %.9f seconds\n", time_elapsed);
            print_maze(maze, height, width);
            save_results_to_file("wavefront_results.txt", "Wavefront Algorithm (Lee)",
                height, width, start, finish,
                path_found, visited_count[1], visited_count[0],
                time_elapsed, maze);
            break;
        }
        case 5: {
            int visited_count[2] = { 0, 0 };
            clear_path_marks(maze, height, width);
            maze[start.x][start.y] = START;
            maze[finish.x][finish.y] = FINISH;
            printf("\n=== A* ALGORITHM ===\n");
            LARGE_INTEGER frequency, start_time, end_time;
            QueryPerformanceFrequency(&frequency);
            QueryPerformanceCounter(&start_time);
            path_found = astar_algorithm(maze, height, width, start, finish, visited_count);
            QueryPerformanceCounter(&end_time);
            double time_elapsed = (double)(end_time.QuadPart - start_time.QuadPart) / frequency.QuadPart;
            if (path_found) {
                printf("Path found! Length: %d steps\n", visited_count[1]);
                printf("Cells visited: %d\n", visited_count[0]);
            }
            else {
                printf("Path not found!\n");
            }
            printf("Time: %.9f seconds\n", time_elapsed);
            print_maze(maze, height, width);
            save_results_to_file("astar_results.txt", "A* Algorithm",
                height, width, start, finish,
                path_found, visited_count[1], visited_count[0],
                time_elapsed, maze);
            break;
        }
        case 6:
            clear_path_marks(maze, height, width);
            maze[start.x][start.y] = START;
            maze[finish.x][finish.y] = FINISH;
            path_found = false;
            printf("Путь и метки очищены.\n");
            break;
        case 7:
            print_maze(maze, height, width);
            break;
        case 8: {
            printf("\n=== ALGORITHM COMPARISON ===\n");
            int maze_copy[MAX_HEIGHT][MAX_WIDTH];
            for (int i = 0; i < height; i++) {
                for (int j = 0; j < width; j++) {
                    maze_copy[i][j] = maze[i][j];
                }
            }
            clear_path_marks(maze, height, width);
            maze[start.x][start.y] = START;
            maze[finish.x][finish.y] = FINISH;
            int wave_visited[2] = { 0, 0 };
            LARGE_INTEGER frequency, wave_begin, wave_end;
            QueryPerformanceFrequency(&frequency);
            QueryPerformanceCounter(&wave_begin);
            bool wave_result = wavefront_algorithm(maze, height, width, start, finish, wave_visited);
            QueryPerformanceCounter(&wave_end);
            double wave_time = (double)(wave_end.QuadPart - wave_begin.QuadPart) / frequency.QuadPart;
            char wave_result_str[512];
            sprintf(wave_result_str,
                "WAVEFRONT ALGORITHM:\n"
                "Path found: %s\n"
                "Path length: %d steps\n"
                "Cells visited: %d\n"
                "Time: %.9f seconds\n"
                "Efficiency: %.2f%% of maze",
                wave_result ? "YES" : "NO",
                wave_visited[1], wave_visited[0],
                wave_time,
                (float)wave_visited[0] / (height * width) * 100);
            for (int i = 0; i < height; i++) {
                for (int j = 0; j < width; j++) {
                    maze[i][j] = maze_copy[i][j];
                }
            }
            clear_path_marks(maze, height, width);
            maze[start.x][start.y] = START;
            maze[finish.x][finish.y] = FINISH;
            int astar_visited[2] = { 0, 0 };
            LARGE_INTEGER astar_begin, astar_end;
            QueryPerformanceCounter(&astar_begin);
            bool astar_result = astar_algorithm(maze, height, width, start, finish, astar_visited);
            QueryPerformanceCounter(&astar_end);
            double astar_time = (double)(astar_end.QuadPart - astar_begin.QuadPart) / frequency.QuadPart;
            char astar_result_str[512];
            sprintf(astar_result_str,
                "A* ALGORITHM:\n"
                "Path found: %s\n"
                "Path length: %d steps\n"
                "Cells visited: %d\n"
                "Time: %.9f seconds\n"
                "Efficiency: %.2f%% of maze",
                astar_result ? "YES" : "NO",
                astar_visited[1], astar_visited[0],
                astar_time,
                (float)astar_visited[0] / (height * width) * 100);
            printf("+----------------+----------------+----------------+\n");
            printf("| Parameter      | Wavefront      | A*             |\n");
            printf("+----------------+----------------+----------------+\n");
            printf("| Path found     | %-14s | %-14s |\n",
                wave_result ? "YES" : "NO", astar_result ? "YES" : "NO");
            printf("| Path length    | %-14d | %-14d |\n",
                wave_visited[1], astar_visited[1]);
            printf("| Cells visited  | %-14d | %-14d |\n",
                wave_visited[0], astar_visited[0]);
            printf("| Time (seconds) | %-14.9f | %-14.9f |\n",
                wave_time, astar_time);
            printf("+----------------+----------------+----------------+\n");
            save_comparison_to_file("algorithm_comparison.txt",
                height, width, start, finish,
                wave_result_str, astar_result_str);
            for (int i = 0; i < height; i++) {
                for (int j = 0; j < width; j++) {
                    maze[i][j] = maze_copy[i][j];
                }
            }
            maze[start.x][start.y] = START;
            maze[finish.x][finish.y] = FINISH;
            break;
        }
        case 0:
            running = false;
            printf("Выход из программы.\n");
            break;
        default:
            printf("Неверный выбор! Введите число от 0 до 8.\n");
        }
    }
    return 0;
}