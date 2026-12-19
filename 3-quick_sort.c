#include "sort.h"

/**
 * swap_print - Swap two positions and print the array
 * @array: Array to sort
 * @size: Full array size
 * @i: First index
 * @j: Second index
 */
static void swap_print(int *array, size_t size, size_t i, size_t j)
{
	int temp;

	if (i == j)
		return;

	temp = array[i];
	array[i] = array[j];
	array[j] = temp;
	print_array(array, size);
}

/**
 * sort_range - Sort a range using Lomuto partitioning
 * @array: Array to sort
 * @size: Full array size
 * @start: First index
 * @end: Exclusive upper bound
 */
static void sort_range(int *array, size_t size, size_t start, size_t end)
{
	size_t i, j;
	int pivot;

	if (end - start < 2)
		return;

	pivot = array[end - 1];
	i = start;
	for (j = start; j < end - 1; j++)
	{
		if (array[j] <= pivot)
		{
			swap_print(array, size, i, j);
			i++;
		}
	}
	swap_print(array, size, i, end - 1);
	sort_range(array, size, start, i);
	sort_range(array, size, i + 1, end);
}

/**
 * quick_sort - Sort integers in ascending order
 * @array: Array to sort
 * @size: Number of elements
 */
void quick_sort(int *array, size_t size)
{
	if (array && size > 1)
		sort_range(array, size, 0, size);
}
