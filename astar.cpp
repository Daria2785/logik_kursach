#include "headers.h"

int manhattan_distance(Point a, Point b) {
	return abs(a.x - b.x) + abs(a.y - b.y); //старт финиш
}

// проверка €чейки а
static bool is_cell_valid_astar(int maze[MAX_HEIGHT][MAX_WIDTH], int height, int width,
	int x, int y) {
	if (x < 0 || x >= height || y < 0 || y >= width) {
		return false;
	}
	return (maze[x][y] != WALL);
}

//восстановление пути
static int reconstruct_path_astar(int maze[MAX_HEIGHT][MAX_WIDTH],
	Point parent[MAX_HEIGHT][MAX_WIDTH],
	Point start, Point finish,
	int g_score[MAX_HEIGHT][MAX_WIDTH]) {
	Point current = finish;
	int path_length = g_score[finish.x][finish.y];

	while (current.x != start.x || current.y != start.y) {
		if (maze[current.x][current.y] != FINISH && maze[current.x][current.y] != START) {
			maze[current.x][current.y] = PATH;
		}
		current = parent[current.x][current.y];
	}

	return path_length;
}

// функ алг а
bool astar_algorithm(int maze[MAX_HEIGHT][MAX_WIDTH], int height, int width,
	Point start, Point finish, int visited_count[2]) {

	int g_score[MAX_HEIGHT][MAX_WIDTH];
	int f_score[MAX_HEIGHT][MAX_WIDTH];

	Point parent[MAX_HEIGHT][MAX_WIDTH];

	// иниц куч
	MinHeap open_set;
	init_heap(&open_set);

	// иниц массива
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			g_score[i][j] = INF;
			f_score[i][j] = INF;
			parent[i][j].x = -1;
			parent[i][j].y = -1;
		}
	}

	// нач т
	g_score[start.x][start.y] = 0;
	f_score[start.x][start.y] = manhattan_distance(start, finish);

	Node start_node = { {start.x, start.y}, f_score[start.x][start.y] };
	heap_push(&open_set, start_node);

	// цикл а
	while (!is_heap_empty(&open_set)) {
		Node current_node = heap_pop(&open_set);
		Point current = current_node.pt;

		if (maze[current.x][current.y] != START && maze[current.x][current.y] != FINISH) {
			maze[current.x][current.y] = VISITED;
		}

		//если пришли к финиш
		if (current.x == finish.x && current.y == finish.y) {
			int path_length = reconstruct_path_astar(maze, parent, start, finish, g_score);
			visited_count[0] = count_visited_cells_astar(g_score, height, width);
			visited_count[1] = path_length;
			return true;
		}

		// проверка соседушек
		for (int dir = 0; dir < DIRECTIONS; dir++) {
			int new_x = current.x + dx[dir];
			int new_y = current.y + dy[dir];

			if (!is_cell_valid_astar(maze, height, width, new_x, new_y)) {
				continue;
			}
			//раст до соседа
			int tentative_g = g_score[current.x][current.y] + 1;

			if (tentative_g < g_score[new_x][new_y]) {
				// обнова инфы
				parent[new_x][new_y] = current;
				g_score[new_x][new_y] = tentative_g;
				Point neighbor_point = { new_x, new_y };
				f_score[new_x][new_y] = tentative_g + manhattan_distance(neighbor_point, finish);

				Node neighbor_node = { {new_x, new_y}, f_score[new_x][new_y] };
				heap_push(&open_set, neighbor_node);
			}
		}
	}

	// не нашли дорогу
	visited_count[0] = count_visited_cells_astar(g_score, height, width);
	visited_count[1] = 0;
	return false;
}

// скок посетили
int count_visited_cells_astar(int g_score[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
	int count = 0;
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			if (g_score[i][j] != INF) {
				count++;
			}
		}
	}
	return count;
}