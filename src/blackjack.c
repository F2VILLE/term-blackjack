/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blackjack.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdeville <fdeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 02:58:51 by fdeville          #+#    #+#             */
/*   Updated: 2025/09/19 04:14:19 by fdeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blackjack.h"
#include <stdlib.h>

t_card	*get_card_pack(void)
{
	t_card	*card_pack;
	int		i;
	int		j;
	int		idx;

	i = 0;
	j = 0;
	idx = 0;
	card_pack = (t_card *)malloc((4 * 13) * sizeof(t_card));
	while (i < 4)
	{
		j = 1;
		while (j < 14)
		{
			card_pack[idx].value = j;
			card_pack[idx].suit = (t_suit)i;
			j++;
			idx++;
		}
		i++;
	}
	return (card_pack);
}

char	*suit_to_str(t_suit suit)
{
	if (suit == HEARTS)
		return ("♥");
	if (suit == DIAMONDS)
		return ("♦");
	if (suit == CLUBS)
		return ("♣");
	if (suit == SPADES)
		return ("♠");
	return ("?");
}

char	*value_to_str(unsigned char val)
{
	if (val == 13)
		return ("K");
	if (val == 12)
		return ("Q");
	if (val == 11)
		return ("J");
	if (val == 10)
		return ("10");
	if (val == 9)
		return ("9");
	if (val == 8)
		return ("8");
	if (val == 7)
		return ("7");
	if (val == 6)
		return ("6");
	if (val == 5)
		return ("5");
	if (val == 4)
		return ("4");
	if (val == 3)
		return ("3");
	if (val == 2)
		return ("2");
	if (val == 1)
		return ("A");
	return ("?");
}

size_t	cp_len(t_card *card_pack)
{
	size_t	i;

	i = 0;
	while (card_pack[i].value != 0)
		i++;
	return (i);
}

t_card	*shuffle(t_card *card_pack, int n)
{
	size_t			len;
	size_t			i;
	int				a;
	int				b;
	unsigned char	temp_v;
	t_suit			temp_s;

	len = cp_len(card_pack);
	i = 0;
	while (i < len / 2)
	{
		a = rand() % len;
		b = rand() % len;
		temp_v = card_pack[a].value;
		temp_s = card_pack[a].suit;
		card_pack[a].value = card_pack[b].value;
		card_pack[a].suit = card_pack[b].suit;
		card_pack[b].value = temp_v;
		card_pack[b].suit = temp_s;
		i++;
	}
	if (n > 0)
		return (shuffle(card_pack, n - 1));
	return (card_pack);
}

t_card	get_card(t_card *card_pack)
{
	int		l;
	t_card	card;

	l = (int)cp_len(card_pack);
	if (l == 0)
	{
		card.value = 0;
		card.suit = 0;
		return (card);
	}
	card = card_pack[l - 1];
	card_pack[l - 1].suit = 0;
	card_pack[l - 1].value = 0;
	return (card);
}

void	free_card_pack(t_card *card_pack)
{
	free(card_pack);
}
