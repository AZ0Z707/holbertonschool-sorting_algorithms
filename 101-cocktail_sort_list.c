#include "sort.h"

/**
 * swap_pair - Exchanges two nodes that are next to each other
 * @head: Address of the list head
 * @a: First node of the pair
 * @b: Second node of the pair
 */
void swap_pair(listint_t **head, listint_t *a, listint_t *b)
{
	listint_t *before = a->prev, *after = b->next;

	b->prev = before;
	b->next = a;
	a->prev = b;
	a->next = after;

	if (before)
		before->next = b;
	if (after)
		after->prev = a;
	if (*head == a)
		*head = b;

	print_list(*head);
}

/**
 * pass_forward - Carries the biggest value to the end of the unsorted part
 * @head: Address of the list head
 * @first: First node of the unsorted part
 * @stop: Node just after the unsorted part, or NULL
 *
 * Return: The node that is now in its final place, or NULL if nothing moved
 */
listint_t *pass_forward(listint_t **head, listint_t *first, listint_t *stop)
{
	listint_t *big = first;
	int moved = 0;

	while (big->next != stop)
	{
		if (big->n > big->next->n)
		{
			swap_pair(head, big, big->next);
			moved = 1;
		}
		else
			big = big->next;
	}

	return (moved ? big : NULL);
}

/**
 * pass_backward - Carries the smallest value to the start of the unsorted part
 * @head: Address of the list head
 * @last: Last node of the unsorted part
 * @stop: Node just before the unsorted part, or NULL
 *
 * Return: The node that is now in its final place, or NULL if nothing moved
 */
listint_t *pass_backward(listint_t **head, listint_t *last, listint_t *stop)
{
	listint_t *small = last;
	int moved = 0;

	while (small->prev != stop)
	{
		if (small->prev->n > small->n)
		{
			swap_pair(head, small->prev, small);
			moved = 1;
		}
		else
			small = small->prev;
	}

	return (moved ? small : NULL);
}

/**
 * cocktail_sort_list - Cocktail shaker sort that shrinks from both ends
 * @list: Address of the list head
 */
void cocktail_sort_list(listint_t **list)
{
	listint_t *left = NULL, *right = NULL;

	if (!list || !*list || !(*list)->next)
		return;

	do {
		right = pass_forward(list, left ? left->next : *list, right);
		if (!right || right->prev == left)
			return;
		left = pass_backward(list, right->prev, left);
	} while (left && left->next != right);
}
