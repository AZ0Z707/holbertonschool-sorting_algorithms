#include <stdlib.h>
#include "sort.h"

/**
 * digit_at - Reads one digit of a number
 * @number: Number to read
 * @skip: How many digits to skip from the right
 *
 * Return: The digit, from 0 to 9
 */
int digit_at(int number, int skip)
{
	while (skip--)
		number /= 10;

	return (number % 10);
}

/**
 * count_digits - Counts the digits of the longest number in an array
 * @array: Array of numbers >= 0
 * @size: Size of the array
 *
 * Return: Number of digits (0 if every number is 0)
 */
int count_digits(const int *array, size_t size)
{
	int digits, longest = 0, number;
	size_t i;

	for (i = 0; i < size; i++)
	{
		digits = 0;
		for (number = array[i]; number > 0; number /= 10)
			digits++;
		if (digits > longest)
			longest = digits;
	}

	return (longest);
}

/**
 * radix_sort - LSD radix sort that collects the numbers digit by digit
 * @array: Array of numbers >= 0
 * @size: Size of the array
 */
void radix_sort(int *array, size_t size)
{
	int *copy, digits, skip, digit;
	size_t i, next;

	if (!array || size < 2)
		return;

	copy = malloc(size * sizeof(*copy));
	if (!copy)
		return;

	digits = count_digits(array, size);
	for (skip = 0; skip < digits; skip++)
	{
		for (i = 0; i < size; i++)
			copy[i] = array[i];

		next = 0;
		for (digit = 0; digit < 10; digit++)
			for (i = 0; i < size; i++)
				if (digit_at(copy[i], skip) == digit)
					array[next++] = copy[i];

		print_array(array, size);
	}

	free(copy);
}
