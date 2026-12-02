/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotates.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:12:47 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 10:12:48 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "push_swap.h"

void	ra(t_stacks *s)
{
	rotate(&s->a);
	display_move(s, OP_RA, "ra");
}

void	rb(t_stacks *s)
{
	rotate(&s->b);
	display_move(s, OP_RB, "rb");
}

void	rr(t_stacks *s)
{
	rotate(&s->a);
	rotate(&s->b);
	display_move(s, OP_RR, "rr");
}
