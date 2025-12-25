#ifndef HEADERS_H
#define HEADERS_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <time.h>

#define WALL 1
#define EMPTY 0
#define START 2
#define FINISH 3
#define PATH 4
#define VISITED 5
#define INF INT_MAX

#define MAX_HEIGHT 100
#define MAX_WIDTH 100

#define DIRECTIONS 4
static const int dx[4] = { -1, 0, 1, 0 };
static const int dy[4] = { 0, 1, 0, -1 };

typedef struct {
	int x, y;
} Point;

typedef struct {
	Point pt;
	int f_score;
} Node;

typedef struct {
	Point items[MAX_HEIGHT * MAX_WIDTH];
	int front, rear;
} Queue;

typedef struct {
	Node items[MAX_HEIGHT * MAX_WIDTH];
	int size;
} MinHeap;

void save_results_to_file(const char* filename,
	const char* algorithm_name,
	int maze_height, int maze_width,
	Point start, Point finish,
	bool path_found,
	int path_length,
	int cells_visited,
	double time_elapsed,
	int maze[MAX_HEIGHT][MAX_WIDTH]);

void set_start_finish();

void print_maze(int maze[MAX_HEIGHT][MAX_WIDTH], int height, int width);
void generate_random_maze(int maze[MAX_HEIGHT][MAX_WIDTH], int height, int width, float wall_probability);
int load_test_maze(int maze[MAX_HEIGHT][MAX_WIDTH], int choice);
void clear_path_marks(int maze[MAX_HEIGHT][MAX_WIDTH], int height, int width);

bool wavefront_algorithm(int maze[MAX_HEIGHT][MAX_WIDTH], int height, int width,
	Point start, Point finish, int visited_count[2]);
int count_visited_cells(int dist[MAX_HEIGHT][MAX_WIDTH], int height, int width);

bool astar_algorithm(int maze[MAX_HEIGHT][MAX_WIDTH], int height, int width,
	Point start, Point finish, int visited_count[2]);
int manhattan_distance(Point a, Point b);
int count_visited_cells_astar(int g_score[MAX_HEIGHT][MAX_WIDTH], int height, int width);

void init_queue(Queue* q);
bool is_queue_empty(Queue* q);
void enqueue(Queue* q, Point p);
Point dequeue(Queue* q);

void save_comparison_to_file(const char* filename,
	int maze_height, int maze_width,
	Point start, Point finish,
	const char* wavefront_result,
	const char* astar_result);

void init_heap(MinHeap* heap);
bool is_heap_empty(MinHeap* heap);
void heap_push(MinHeap* heap, Node node);
Node heap_pop(MinHeap* heap);

#endif