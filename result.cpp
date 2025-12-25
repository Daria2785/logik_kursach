#define _CRT_SECURE_NO_WARNINGS
#include "headers.h"

void save_results_to_file(const char* filename,
	const char* algorithm_name,
	int maze_height, int maze_width,
	Point start, Point finish,
	bool path_found,
	int path_length,
	int cells_visited,
	double time_elapsed,
	int maze[MAX_HEIGHT][MAX_WIDTH]) {
	FILE* file = fopen(filename, "a");
	if (file == NULL) {
		printf("Error: cannot open file %s for writing!\n", filename);
		return;
	}
	time_t now = time(NULL);
	struct tm* timeinfo = localtime(&now);
	fprintf(file, "\n========================================\n");
	fprintf(file, "RESULTS - %s\n", algorithm_name);
	fprintf(file, "Date: %02d.%02d.%04d %02d:%02d:%02d\n",
		timeinfo->tm_mday, timeinfo->tm_mon + 1, timeinfo->tm_year + 1900,
		timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
	fprintf(file, "========================================\n");
	fprintf(file, "Maze size: %d x %d\n", maze_height, maze_width);
	fprintf(file, "Start: (%d, %d)\n", start.x, start.y);
	fprintf(file, "Finish: (%d, %d)\n", finish.x, finish.y);
	fprintf(file, "Path found: %s\n", path_found ? "YES" : "NO");
	if (path_found) {
		fprintf(file, "Path length: %d steps\n", path_length);
	}
	fprintf(file, "Cells visited: %d\n", cells_visited);
	fprintf(file, "Time elapsed: %.6f seconds\n", time_elapsed);
	if (path_found && maze_height * maze_width > 0) {
		float efficiency = (float)cells_visited / (maze_height * maze_width) * 100;
		fprintf(file, "Search efficiency: %.2f%% of maze\n", efficiency);
	}
	fprintf(file, "\nMaze visualization:\n");
	for (int i = 0; i < maze_height; i++) {
		for (int j = 0; j < maze_width; j++) {
			switch (maze[i][j]) {
			case WALL:      fprintf(file, "#"); break;
			case EMPTY:     fprintf(file, " "); break;
			case START:     fprintf(file, "S"); break;
			case FINISH:    fprintf(file, "F"); break;
			case PATH:      fprintf(file, "*"); break;
			case VISITED:   fprintf(file, "·"); break;
			default:        fprintf(file, "?"); break;
			}
		}
		fprintf(file, "\n");
	}
	fprintf(file, "Legend: S - start, F - finish, ● - path, · - visited, ▓ - wall\n");
	fprintf(file, "========================================\n\n");
	fclose(file);
	printf("Results saved to file: %s\n", filename);
}

void save_comparison_to_file(const char* filename,
	int maze_height, int maze_width,
	Point start, Point finish,
	const char* wavefront_result,
	const char* astar_result) {
	FILE* file = fopen(filename, "a");
	if (file == NULL) {
		printf("Error: cannot open file %s for writing!\n", filename);
		return;
	}
	time_t now = time(NULL);
	struct tm* timeinfo = localtime(&now);
	fprintf(file, "\n========================================\n");
	fprintf(file, "ALGORITHM COMPARISON\n");
	fprintf(file, "Date: %02d.%02d.%04d %02d:%02d:%02d\n",
		timeinfo->tm_mday, timeinfo->tm_mon + 1, timeinfo->tm_year + 1900,
		timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
	fprintf(file, "Maze size: %d x %d\n", maze_height, maze_width);
	fprintf(file, "Start: (%d, %d), Finish: (%d, %d)\n",
		start.x, start.y, finish.x, finish.y);
	fprintf(file, "========================================\n");
	fprintf(file, "\n%s\n", wavefront_result);
	fprintf(file, "\n%s\n", astar_result);
	fprintf(file, "========================================\n\n");
	fclose(file);
	printf("Comparison saved to file: %s\n", filename);
}