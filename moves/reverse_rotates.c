/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotates.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:12:44 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 16:35:40 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	reverse_rotate(t_array *a)
{
	int	temp;

	if (a->size < 2)
		return ;
	temp = a->array[a->size - 1];
	ft_memmove(&a->array[1], &a->array[0], sizeof(int) * (a->size - 1));
	a->array[0] = temp;
}

void	rra(t_stacks *s)
{
	reverse_rotate(&s->a);
	display_move(s, OP_RRA, "rra");
}

void	rrb(t_stacks *s)
{
	reverse_rotate(&s->b);
	display_move(s, OP_RRB, "rrb");
}

void	rrr(t_stacks *s)
{
	reverse_rotate(&s->a);
	reverse_rotate(&s->b);
	display_move(s, OP_RRR, "rrr");
}
