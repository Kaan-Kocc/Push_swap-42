/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   order.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:13:16 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 10:13:16 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include "push_swap.h"

int	is_sorted(t_array *a)
{
	int	i;

	if (a->size <= 1)
		return (1);
	i = 0;
	while (i < a->size - 1)
	{
		if (a->array[i] > a->array[i + 1])
			return (0);
		i++;
	}
	return (1);
}

double	compute_disorder(t_array *a)
{
	int		i;
	int		j;
	long	mistakes;
	long	total_pairs;

	mistakes = 0;
	total_pairs = 0;
	i = 0;
	while (i < a->size)
	{
		j = i + 1;
		while (j < a->size)
		{
			total_pairs++;
			if (a->array[i] > a->array[j])
				mistakes++;
			j++;
		}
		i++;
	}
	if (total_pairs == 0)
		return (0.0);
	return ((double)mistakes / (double)total_pairs);
}

void	sort_adaptive(t_stacks *s)
{
	double	disorder;

	if (!s || is_sorted(&s->a))
		return ;
	disorder = compute_disorder(&s->a);
	if (disorder < 0.2)
		sort_simple(s);
	else if (disorder < 0.5)
		sort_medium(s);
	else
		sort_complex(s);
}