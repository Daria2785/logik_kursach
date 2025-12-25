#include "headers.h"

static bool is_cell_valid(int maze[MAX_HEIGHT][MAX_WIDTH], int height, int width,
	int x, int y, int dist[MAX_HEIGHT][MAX_WIDTH]) {
	if (x < 0 || x >= height || y < 0 || y >= width) {
		return false;
	}
	if (maze[x][y] == WALL) {
		return false;
	}
	if (dist[x][y] != -1) {
		return false;
	}
	return true;
}

static int reconstruct_path(int maze[MAX_HEIGHT][MAX_WIDTH],
	Point parent[MAX_HEIGHT][MAX_WIDTH],
	Point start, Point finish) {
	Point current = finish;
	int path_length = 0;
	while (current.x != start.x || current.y != start.y) {
		if (maze[current.x][current.y] != FINISH && maze[current.x][current.y] != START) {
			maze[current.x][current.y] = PATH;
		}
		current = parent[current.x][current.y];
		path_length++;
	}
	return path_length;
}

bool wavefront_algorithm(int maze[MAX_HEIGHT][MAX_WIDTH], int height, int width,
	Point start, Point finish, int visited_count[2]) {
	int dist[MAX_HEIGHT][MAX_WIDTH];
	Point parent[MAX_HEIGHT][MAX_WIDTH];
	Queue queue;
	init_queue(&queue);
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			dist[i][j] = -1;
			parent[i][j].x = -1;
			parent[i][j].y = -1;
		}
	}
	dist[start.x][start.y] = 0;
	enqueue(&queue, start);
	while (!is_queue_empty(&queue)) {
		Point current = dequeue(&queue);
		if (current.x == finish.x && current.y == finish.y) {
			int path_length = reconstruct_path(maze, parent, start, finish);
			visited_count[0] = count_visited_cells(dist, height, width);
			visited_count[1] = path_length;
			return true;
		}
		for (int dir = 0; dir < DIRECTIONS; dir++) {
			int new_x = current.x + dx[dir];
			int new_y = current.y + dy[dir];
			if (is_cell_valid(maze, height, width, new_x, new_y, dist)) {
				dist[new_x][new_y] = dist[current.x][current.y] + 1;
				parent[new_x][new_y] = current;
				Point neighbor = { new_x, new_y };
				enqueue(&queue, neighbor);
				if (maze[new_x][new_y] != START && maze[new_x][new_y] != FINISH) {
					maze[new_x][new_y] = VISITED;
				}
			}
		}
	}
	visited_count[0] = count_visited_cells(dist, height, width);
	visited_count[1] = 0;
	return false;
}

int count_visited_cells(int dist[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
	int count = 0;
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			if (dist[i][j] != -1) {
				count++;
			}
		}
	}
	return count;
}