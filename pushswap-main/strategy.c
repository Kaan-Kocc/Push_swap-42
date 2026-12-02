/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strategy.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:04:33 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 11:04:35 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	run_strategy(t_stacks *s, t_flags *flags)
{
	if (flags->strategy == STRAT_SIMPLE)
		sort_simple(s);
	else if (flags->strategy == STRAT_MEDIUM)
		sort_medium(s);
	else if (flags->strategy == STRAT_COMPLEX)
		sort_complex(s);
	else
		sort_adaptive(s);
}
