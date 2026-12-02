/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pushes.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:12:33 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 16:36:03 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	pa(t_stacks *s)
{
	push(&s->a, &s->b);
	display_move(s, OP_PA, "pa");
}

void	pb(t_stacks *s)
{
	push(&s->b, &s->a);
	display_move(s, OP_PB, "pb");
}
