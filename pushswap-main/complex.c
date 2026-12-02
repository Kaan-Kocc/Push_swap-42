/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:13:01 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 16:22:31 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include "push_swap.h"

static int	get_index(t_array *a, int val)
{
	int	i;
	int	idx;

	i = 0;
	idx = 0;
	while (i < a->size)
	{
		if (a->array[i] < val)
			idx++;
		i++;
	}
	return (idx);
}

static int	get_max_bits(int size)
{
	int	max_idx;
	int	bits;

	max_idx = size - 1;
	bits = 0;
	while ((max_idx >> bits) != 0)
		bits++;
	return (bits);
}

static void	radix_bit_pass(t_stacks *s, int bit, int size)
{
	int	i;
	int	idx;

	i = 0;
	while (i < size)
	{
		idx = get_index(&s->a, s->a.array[0]);
		if (((idx >> bit) & 1) == 0)
			pb(s);
		else
			ra(s);
		i++;
	}
	while (s->b.size > 0)
		pa(s);
}

void	sort_complex(t_stacks *s)
{
	int	max_bits;
	int	bit;
	int	size;

	if (!s || is_sorted(&s->a))
		return ;
	size = s->a.size;
	max_bits = get_max_bits(size);
	bit = 0;
	while (bit < max_bits)
	{
		radix_bit_pass(s, bit, size);
		bit++;
	}
}