/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdeville <fdeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 03:27:01 by fdeville          #+#    #+#             */
/*   Updated: 2025/09/19 04:56:24 by fdeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blackjack.h"
#include <stdio.h>
#include <time.h>
#include <unistd.h>

int ask_for_bet(int wallet)
{
	int bet;
	char buf[256];
	bet = 0;
	while (bet <= 0 || bet > wallet)
	{
		printf("Place your bets : ");
		fflush(stdout);
		read(0, buf, 256);
		bet = atoi(buf);
	}
	return (bet);
}

int ask_for_action()
{
	int valid;
	char inp;
	int choice;

	valid = 0;
	printf("[HIT - STAY - DOUBLE] (0 - 1 - 2 | q) : ");
	fflush(stdout);
	while (!valid)
	{
		read(0, &inp, 1);
		if (inp == '\n')
			continue;
		choice = inp - '0';
		if (inp == 'q')
			choice = -1;
		if (choice >= 0 && choice <= 2)
			return choice;
		else
			printf("invalid option.\n");
		fflush(stdout);
		printf("[HIT - STAY - DOUBLE] (0 - 1 - 2 | q) : ");
		fflush(stdout);
	}
	return (choice);
}

int main(void)
{
	srand(time(NULL));
	t_card *card_pack;
	int wallet;
	int		bet;
	t_hand dealer;
	t_hand player;

	card_pack = get_card_pack();
	shuffle(card_pack, (rand() % 6) + 4);

	wallet = 100;

	printf("Wallet -> %d$\n\n", wallet);
	fflush(stdout);
	bet = ask_for_bet(wallet);

	wallet = wallet - bet;
	printf("Wallet -> %d$\n\n", wallet);
	fflush(stdout);

	player.card = get_card(card_pack);

	dealer.card = get_card(card_pack);

	player.next = (t_hand *)malloc(sizeof(t_hand));
	player.next->card = get_card(card_pack);

	dealer.next = (t_hand *)malloc(sizeof(t_hand));
	dealer.next->card = get_card(card_pack);
	
	t_hand current;
	printf("Dealer :\n");
	fflush(stdout);

	current = dealer;
	while (1)
	{
		printf("[%s%s] ", value_to_str(current.card.value), suit_to_str(current.card.suit));
		if (current.next == NULL)
			break;
		current = *(current.next);
	}
	printf("\n");
	fflush(stdout);
	printf("You :]\n");
	current = player;
	while (1)
	{
		printf("[%s%s] ", value_to_str(current.card.value), suit_to_str(current.card.suit));
		if (current.next == NULL)
			break;
		current = *(current.next);
	}
	fflush(stdout);

	printf("\n");



	free_card_pack(card_pack);
	return (0);
}
