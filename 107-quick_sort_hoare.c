#include "sort.h"

/**
 * split_hoare - Moves small values to the left and big ones to the right
 * @left: Pointer to the first value of the part
 * @right: Pointer to the last value of the part, used as the pivot
 * @array: Whole array, used for printing
 * @size: Size of the whole array
 *
 * Return: Pointer to the first value of the right side
 */
int *split_hoare(int *left, int *right, int *array, size_t size)
{
	int pivot = *right, swap;

	for (;; left++, right--)
	{
		while (*left < pivot)
			left++;
		while (*right > pivot)
			right--;

		if (left >= right)
			return (left);

		swap = *left;
		*left = *right;
		*right = swap;
		print_array(array, size);
	}
}

/**
 * sort_between - Sorts the values between two pointers
 * @left: Pointer to the first value
 * @right: Pointer to the last value
 * @array: Whole array, used for printing
 * @size: Size of the whole array
 */
void sort_between(int *left, int *right, int *array, size_t size)
{
	int *border;

	while (left < right)
	{
		border = split_hoare(left, right, array, size);
		if (border > left)
			sort_between(left, border - 1, array, size);
		left = border;
	}
}

/**
 * quick_sort_hoare - Quick sort that uses the Hoare partition scheme
 * @array: Array to sort
 * @size: Size of the array
 */
void quick_sort_hoare(int *array, size_t size)
{
	if (array && size > 1)
		sort_between(array, array + size - 1, array, size);
}
