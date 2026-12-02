/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:13:47 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 16:22:13 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include "push_swap.h"

static int	find_min_idx(t_array *a)
{
	int	i;
	int	min_idx;

	i = 1;
	min_idx = 0;
	while (i < a->size)
	{
		if (a->array[i] < a->array[min_idx])
			min_idx = i;
		i++;
	}
	return (min_idx);
}

static void	sort_three(t_stacks *s)
{
	int	*arr;

	arr = s->a.array;
	if (s->a.size < 2 || is_sorted(&s->a))
		return ;
	if (s->a.size == 2)
		return (sa(s));
	if (arr[0] > arr[1] && arr[1] < arr[2] && arr[0] < arr[2])
		sa(s);
	else if (arr[0] > arr[1] && arr[1] > arr[2])
	{
		sa(s);
		rra(s);
	}
	else if (arr[0] > arr[1] && arr[1] < arr[2] && arr[0] > arr[2])
		ra(s);
	else if (arr[0] < arr[1] && arr[1] > arr[2] && arr[0] < arr[2])
	{
		sa(s);
		ra(s);
	}
	else if (arr[0] < arr[1] && arr[1] > arr[2] && arr[0] > arr[2])
		rra(s);
}

static void	move_min_to_b(t_stacks *s)
{
	int	idx;

	idx = find_min_idx(&s->a);
	if (idx <= s->a.size / 2)
	{
		while (idx-- > 0)
			ra(s);
	}
	else
	{
		idx = s->a.size - idx;
		while (idx-- > 0)
			rra(s);
	}
	pb(s);
}

void	sort_simple(t_stacks *s)
{
	if (!s || is_sorted(&s->a))
		return ;
	while (s->a.size > 3)
		move_min_to_b(s);
	sort_three(s);
	while (s->b.size > 0)
		pa(s);
}