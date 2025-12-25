#include "headers.h"

void init_heap(MinHeap* heap) {
	heap->size = 0; //никто не в очеред
}

bool is_heap_empty(MinHeap* heap) { //есть ли ктото в очереди
	return (heap->size == 0);
}

static void heapify_up(MinHeap* heap, int index) { //ктото появился
	while (index > 0) {
		int parent = (index - 1) / 2; //ищем родаков
		if (heap->items[index].f_score >= heap->items[parent].f_score) {
			break;
		}
		// меняемся местами меньше=выше
		Node temp = heap->items[index];
		heap->items[index] = heap->items[parent];
		heap->items[parent] = temp;
		index = parent;
	}
}

static void heapify_down(MinHeap* heap, int index) { //функ вниз извлекаем
	int smallest = index;
	int left = 2 * index + 1;
	int right = 2 * index + 2;
	if (left < heap->size && heap->items[left].f_score < heap->items[smallest].f_score) { //сравниваем
		smallest = left;
	}
	if (right < heap->size && heap->items[right].f_score < heap->items[smallest].f_score) { //и тут сравниваем
		smallest = right;
	}
	if (smallest != index) { //если нам срочнее меняем мест
		Node temp = heap->items[index];
		heap->items[index] = heap->items[smallest];
		heap->items[smallest] = temp;
		heapify_down(heap, smallest);
	}
}

void heap_push(MinHeap* heap, Node node) { //го в кучу
	if (heap->size >= MAX_HEIGHT * MAX_WIDTH) {
		printf("Ошибка: куча переполнена!\n");
		return;
	}
	heap->items[heap->size] = node;
	heapify_up(heap, heap->size);
	heap->size++;
}

Node heap_pop(MinHeap* heap) { //пошли за следующим
	if (heap->size == 0) {
		printf("Ошибка: попытка извлечь из пустой кучи!\n");
		Node empty_node;
		empty_node.pt.x = -1;
		empty_node.pt.y = -1;
		empty_node.f_score = INF;
		return empty_node;
	}
	Node root = heap->items[0];
	heap->items[0] = heap->items[heap->size - 1];
	heap->size--;
	heapify_down(heap, 0);
	return root;
}


