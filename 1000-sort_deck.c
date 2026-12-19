#include <stddef.h>
#include "deck.h"

/**
 * card_rank - Turns the value of a card into a number
 * @card: Card to read
 *
 * Return: 1 for Ace, 2 to 10 for numbers, 11 to 13 for Jack, Queen and King
 */
int card_rank(const card_t *card)
{
	switch (card->value[0])
	{
	case 'A':
		return (1);
	case '1':
		return (10);
	case 'J':
		return (11);
	case 'Q':
		return (12);
	case 'K':
		return (13);
	default:
		return (card->value[0] - '0');
	}
}

/**
 * goes_before - Checks if a card goes before another one
 * @a: First card
 * @b: Second card
 *
 * Return: 1 if a goes before b, 0 otherwise
 */
int goes_before(const card_t *a, const card_t *b)
{
	if (a->kind != b->kind)
		return (a->kind < b->kind);

	return (card_rank(a) < card_rank(b));
}

/**
 * sort_deck - Builds a sorted deck by inserting the cards one by one
 * @deck: Address of the first node of the deck
 */
void sort_deck(deck_node_t **deck)
{
	deck_node_t *sorted = NULL, *node, *rest, *before, *after;

	if (!deck)
		return;

	for (node = *deck; node; node = rest)
	{
		rest = node->next;
		before = NULL;
		after = sorted;
		while (after && goes_before(after->card, node->card))
		{
			before = after;
			after = after->next;
		}

		node->prev = before;
		node->next = after;
		if (after)
			after->prev = node;
		if (before)
			before->next = node;
		else
			sorted = node;
	}

	*deck = sorted;
}
