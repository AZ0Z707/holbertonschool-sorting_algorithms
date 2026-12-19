#include "sort.h"

/**
 * insertion_sort_list - Sorts a doubly linked list by insertion
 * @list: Address of the head pointer
 */
void insertion_sort_list(listint_t **list)
{
	listint_t *current, *next, *left;

	if (list == NULL || *list == NULL)
		return;

	current = (*list)->next;
	while (current != NULL)
	{
		next = current->next;
		while (current->prev && current->prev->n > current->n)
		{
			left = current->prev;
			left->next = current->next;
			if (current->next)
				current->next->prev = left;

			current->prev = left->prev;
			if (left->prev)
				left->prev->next = current;
			else
				*list = current;

			current->next = left;
			left->prev = current;
			print_list(*list);
		}
		current = next;
	}
}
