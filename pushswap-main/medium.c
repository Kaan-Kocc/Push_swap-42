/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:13:10 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 10:13:12 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include "push_swap.h"

static int	get_rank(t_array *a, int val)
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

static int	calc_chunk_size(int size)
{
	int	chunk;

	chunk = 1;
	while (chunk * chunk < size)
		chunk++;
	return (chunk);
}

static void	rotate_to_top_b(t_stacks *s, int idx)
{
	int	rev;

	if (idx <= s->b.size / 2)
	{
		while (idx-- > 0)
			rb(s);
	}
	else
	{
		rev = s->b.size - idx;
		while (rev-- > 0)
			rrb(s);
	}
}

static int	find_max_idx_b(t_array *b)
{
	int	i;
	int	max_idx;

	i = 1;
	max_idx = 0;
	while (i < b->size)
	{
		if (b->array[i] > b->array[max_idx])
			max_idx = i;
		i++;
	}
	return (max_idx);
}

static void	push_chunks_to_b(t_stacks *s)
{
	int	limit;
	int	chunk;
	int	rank;

	chunk = calc_chunk_size(s->a.size);
	limit = chunk;
	while (s->a.size > 0)
	{
		rank = get_rank(&s->a, s->a.array[0]);
		if (rank < limit)
		{
			pb(s);
			if (s->b.size > 1 && get_rank(&s->b, s->b.array[0]) < limit - (chunk / 2))
				rb(s);
			if (s->b.size >= limit)
				limit += chunk;
		}
		else
			ra(s);
	}
}

void	sort_medium(t_stacks *s)
{
	int	max_idx;

	if (!s || is_sorted(&s->a))
		return ;
	push_chunks_to_b(s);
	while (s->b.size > 0)
	{
		max_idx = find_max_idx_b(&s->b);
		rotate_to_top_b(s, max_idx);
		pa(s);
	}
}