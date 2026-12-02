/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   normalize.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:40:00 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 16:44:11 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	rank_of(t_array *a, int val)
{
	int	i;
	int	rank;

	i = 0;
	rank = 0;
	while (i < a->size)
	{
		if (a->array[i] < val)
			rank++;
		i++;
	}
	return (rank);
}

int	normalize(t_array *a)
{
	int	*ranks;
	int	i;

	ranks = malloc(sizeof(int) * (a->size + 1));
	if (!ranks)
		return (0);
	i = 0;
	while (i < a->size)
	{
		ranks[i] = rank_of(a, a->array[i]);
		i++;
	}
	i = 0;
	while (i < a->size)
	{
		a->array[i] = ranks[i];
		i++;
	}
	free(ranks);
	return (1);
}
