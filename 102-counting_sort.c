#include <stdlib.h>
#include "sort.h"

/**
 * find_max - Finds the largest number in an array
 * @array: Array to search
 * @size: Size of the array
 *
 * Return: The largest number
 */
int find_max(const int *array, size_t size)
{
	int max = *array;

	while (size--)
	{
		if (array[size] > max)
			max = array[size];
	}

	return (max);
}

/**
 * counting_sort - Counting sort that refills the array without a copy
 * @array: Array of numbers >= 0
 * @size: Size of the array
 */
void counting_sort(int *array, size_t size)
{
	int *total;
	size_t range, value, i;

	if (!array || size < 2)
		return;

	range = (size_t)find_max(array, size) + 1;
	total = malloc(range * sizeof(*total));
	if (!total)
		return;

	for (value = 0; value < range; value++)
		total[value] = 0;
	for (i = 0; i < size; i++)
		total[array[i]] += 1;
	for (value = 1; value < range; value++)
		total[value] += total[value - 1];
	print_array(total, range);

	/* total[value] is the index where the next bigger value starts */
	for (i = 0, value = 0; i < size; i++)
	{
		while (i >= (size_t)total[value])
			value++;
		array[i] = (int)value;
	}

	free(total);
}
