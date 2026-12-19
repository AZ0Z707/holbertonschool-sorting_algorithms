#include <stdio.h>
#include "sort.h"

/**
 * show_step - Prints the title of a step and the numbers it works on
 * @title: "Merging" or "Result"
 * @part: First number of the step
 * @length: How many numbers are in the step
 * @size: Size of the whole array
 * @dir: 1 for UP, -1 for DOWN
 */
void show_step(const char *title, const int *part, size_t length,
	       size_t size, int dir)
{
	printf("%s [%lu/%lu] (%s):\n", title, (unsigned long)length,
	       (unsigned long)size, dir > 0 ? "UP" : "DOWN");
	print_array(part, length);
}

/**
 * wrong_order - Checks if two numbers are in the wrong order
 * @a: First number
 * @b: Second number
 * @dir: 1 for UP, -1 for DOWN
 *
 * Return: 1 if they must be swapped, 0 otherwise
 */
int wrong_order(int a, int b, int dir)
{
	return (dir > 0 ? a > b : a < b);
}

/**
 * sort_part - Sorts one part, with a loop for the merge
 * @part: First number of the part
 * @length: How many numbers are in the part
 * @size: Size of the whole array
 * @dir: 1 for UP, -1 for DOWN
 */
void sort_part(int *part, size_t length, size_t size, int dir)
{
	size_t step, i;
	int swap;

	if (length < 2)
		return;

	show_step("Merging", part, length, size, dir);
	sort_part(part, length / 2, size, 1);
	sort_part(part + length / 2, length / 2, size, -1);

	for (step = length / 2; step > 0; step /= 2)
	{
		for (i = 0; i + step < length; i++)
		{
			/* skip the second half of every block */
			if ((i / step) % 2 == 1)
				continue;
			if (wrong_order(part[i], part[i + step], dir))
			{
				swap = part[i];
				part[i] = part[i + step];
				part[i + step] = swap;
			}
		}
	}
	show_step("Result", part, length, size, dir);
}

/**
 * bitonic_sort - Bitonic sort for arrays whose size is a power of 2
 * @array: Array to sort
 * @size: Size of the array
 */
void bitonic_sort(int *array, size_t size)
{
	if (array && size > 1)
		sort_part(array, size, size, 1);
}
