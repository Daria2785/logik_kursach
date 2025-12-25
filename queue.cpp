#include "headers.h"

void init_queue(Queue* q) {
	q->front = 0;
	q->rear = -1;
}

bool is_queue_empty(Queue* q) {
	return (q->rear < q->front);
}

void enqueue(Queue* q, Point p) {
	if (q->rear < MAX_HEIGHT * MAX_WIDTH - 1) {
		q->rear++;
		q->items[q->rear] = p;
	}
}

Point dequeue(Queue* q) {
	Point p = q->items[q->front];
	q->front++;
	return p;
}
