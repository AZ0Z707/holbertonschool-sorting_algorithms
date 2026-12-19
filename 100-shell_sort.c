#include "sort.h"

/**
 * sort_with_gap - Runs one pass, swapping neighbors that are a gap apart
 * @array: Array to sort
 * @size: Size of the array
 * @gap: Distance between the compared elements
 */
void sort_with_gap(int *array, size_t size, size_t gap)
{
	size_t start, pos;
	int swap;

	for (start = 0; start + gap < size; start++)
	{
		pos = start;
		while (array[pos] > array[pos + gap])
		{
			swap = array[pos];
			array[pos] = array[pos + gap];
			array[pos + gap] = swap;

			if (pos < gap)
				break;
			pos -= gap;
		}
	}
}

/**
 * shell_sort - Shell sort that uses the Knuth sequence for its gaps
 * @array: Array to sort
 * @size: Size of the array
 */
void shell_sort(int *array, size_t size)
{
	size_t gap;

	if (!array || size < 2)
		return;

	for (gap = 1; gap < size / 3; gap = 3 * gap + 1)
		;

	for (; gap >= 1; gap = (gap - 1) / 3)
	{
		sort_with_gap(array, size, gap);
		print_array(array, size);
	}
}
