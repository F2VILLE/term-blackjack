/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blackjack.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdeville <fdeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 02:58:57 by fdeville          #+#    #+#             */
/*   Updated: 2025/09/19 04:45:11 by fdeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BLACKJACK_H
# define BLACKJACK_H
# include <stdlib.h>

typedef enum e_suit
{
	HEARTS,
	DIAMONDS,
	CLUBS,
	SPADES
}	t_suit;

typedef struct s_card
{
	unsigned char	value;
	t_suit			suit;
}	t_card;

typedef struct s_hand
{
	t_card card;
	struct s_hand *next;
}	t_hand;

char	*suit_to_str(t_suit suit);

char	*value_to_str(unsigned char val);

size_t	cp_len(t_card *card_pack);

t_card	*get_card_pack(void);

t_card	*shuffle(t_card *card_pack, int n);

t_card	get_card(t_card *card_pack);

void	free_card_pack(t_card *card_pack);

#endif