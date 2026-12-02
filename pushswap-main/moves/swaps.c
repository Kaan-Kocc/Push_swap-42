/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swaps.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:12:52 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 16:22:38 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "push_swap.h"

void	sa(t_stacks *s)
{
	swap(&s->a);
	display_move(s, OP_SA, "sa");
}

void	sb(t_stacks *s)
{
	swap(&s->b);
	display_move(s, OP_SB, "sb");
}

void	ss(t_stacks *s)
{
	swap(&s->a);
	swap(&s->b);
	display_move(s, OP_SS, "ss");
}
