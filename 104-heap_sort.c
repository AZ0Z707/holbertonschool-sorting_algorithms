#include "sort.h"

/**
 * bigger_child - Finds the bigger child of a node in the heap
 * @array: Array that holds the heap
 * @heap: Size of the heap
 * @node: Index of the parent
 *
 * Return: Index of the bigger child, or the parent if it has no children
 */
size_t bigger_child(const int *array, size_t heap, size_t node)
{
	size_t left = 2 * node + 1, right = left + 1;

	if (left >= heap)
		return (node);
	if (right < heap && array[right] > array[left])
		return (right);

	return (left);
}

/**
 * push_down - Sinks a value recursively until the heap is valid again
 * @array: Array that holds the heap
 * @size: Size of the whole array, used for printing
 * @heap: Size of the heap
 * @node: Index of the value to sink
 */
void push_down(int *array, size_t size, size_t heap, size_t node)
{
	size_t child = bigger_child(array, heap, node);
	int value = array[node];

	if (array[child] <= value)
		return;

	array[node] = array[child];
	array[child] = value;
	print_array(array, size);
	push_down(array, size, heap, child);
}

/**
 * heap_sort - Heap sort that uses the sift-down method
 * @array: Array to sort
 * @size: Size of the array
 */
void heap_sort(int *array, size_t size)
{
	size_t node = size / 2, heap = size;
	int top;

	if (!array || size < 2)
		return;

	while (node--)
		push_down(array, size, size, node);

	while (--heap)
	{
		top = array[0];
		array[0] = array[heap];
		array[heap] = top;
		print_array(array, size);
		push_down(array, size, heap, 0);
	}
}
