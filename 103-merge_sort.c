#include <stdio.h>
#include <stdlib.h>
#include "sort.h"

/**
 * show_part - Prints a label followed by some numbers
 * @label: Text to print first
 * @part: First number to print
 * @length: How many numbers to print
 */
void show_part(const char *label, const int *part, size_t length)
{
	printf("[%s]: ", label);
	print_array(part, length);
}

/**
 * merge_range - Merges array[start..mid) with array[mid..end)
 * @array: Whole array
 * @copy: Spare array of the same size
 * @start: Start of the left part
 * @mid: End of the left part and start of the right part
 * @end: End of the right part
 */
void merge_range(int *array, int *copy, size_t start, size_t mid, size_t end)
{
	size_t l = start, r = mid, k;

	printf("Merging...\n");
	show_part("left", array + start, mid - start);
	show_part("right", array + mid, end - mid);

	for (k = start; k < end; k++)
		copy[k] = array[k];

	k = start;
	while (l < mid && r < end)
	{
		if (copy[r] < copy[l])
			array[k++] = copy[r++];
		else
			array[k++] = copy[l++];
	}
	while (l < mid)
		array[k++] = copy[l++];

	show_part("Done", array + start, end - start);
}

/**
 * sort_range - Sorts array[start..end), left part first
 * @array: Whole array
 * @copy: Spare array of the same size
 * @start: Start of the part to sort
 * @end: End of the part to sort
 */
void sort_range(int *array, int *copy, size_t start, size_t end)
{
	size_t mid = start + (end - start) / 2;

	if (end - start > 1)
	{
		sort_range(array, copy, start, mid);
		sort_range(array, copy, mid, end);
		merge_range(array, copy, start, mid, end);
	}
}

/**
 * merge_sort - Top-down merge sort
 * @array: Array to sort
 * @size: Size of the array
 */
void merge_sort(int *array, size_t size)
{
	int *copy;

	if (!array || size < 2)
		return;

	copy = malloc(size * sizeof(*copy));
	if (copy)
		sort_range(array, copy, 0, size);
	free(copy);
}
