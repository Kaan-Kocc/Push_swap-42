/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:05:28 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 17:11:01 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_percent(double d)
{
	int	p;

	p = (int)(d * 10000);
	ft_putnbr_fd(p / 100, 2);
	ft_putstr_fd(".", 2);
	if (p % 100 < 10)
		ft_putstr_fd("0", 2);
	ft_putnbr_fd(p % 100, 2);
	ft_putstr_fd("%", 2);
}

static char	*complexity_of(int strategy, double disorder)
{
	if (strategy == STRAT_ADAPTIVE)
	{
		if (disorder < 0.2)
			strategy = STRAT_SIMPLE;
		else if (disorder < 0.5)
			strategy = STRAT_MEDIUM;
		else
			strategy = STRAT_COMPLEX;
	}
	if (strategy == STRAT_SIMPLE)
		return ("O(n^2)");
	if (strategy == STRAT_MEDIUM)
		return ("O(n*sqrt(n))");
	return ("O(n*log(n))");
}

static char	*strategy_name(int strategy)
{
	if (strategy == STRAT_SIMPLE)
		return ("Simple");
	if (strategy == STRAT_MEDIUM)
		return ("Medium");
	if (strategy == STRAT_COMPLEX)
		return ("Complex");
	return ("Adaptive");
}

static void	print_op(char *name, int count)
{
	ft_putstr_fd(" ", 2);
	ft_putstr_fd(name, 2);
	ft_putstr_fd(": ", 2);
	ft_putnbr_fd(count, 2);
}

void	print_bench(t_stacks *s, t_flags *flags, double disorder)
{
	if (!flags->bench)
		return ;
	ft_putstr_fd("[bench] disorder: ", 2);
	print_percent(disorder);
	ft_putstr_fd("\n[bench] strategy: ", 2);
	ft_putstr_fd(strategy_name(flags->strategy), 2);
	ft_putstr_fd(" / ", 2);
	ft_putstr_fd(complexity_of(flags->strategy, disorder), 2);
	ft_putstr_fd("\n[bench]", 2);
	print_op("total_ops", s->total);
	ft_putstr_fd("\n[bench]", 2);
	print_op("sa", s->ops[OP_SA]);
	print_op("sb", s->ops[OP_SB]);
	print_op("ss", s->ops[OP_SS]);
	print_op("pa", s->ops[OP_PA]);
	print_op("pb", s->ops[OP_PB]);
	ft_putstr_fd("\n[bench]", 2);
	print_op("ra", s->ops[OP_RA]);
	print_op("rb", s->ops[OP_RB]);
	print_op("rr", s->ops[OP_RR]);
	print_op("rra", s->ops[OP_RRA]);
	print_op("rrb", s->ops[OP_RRB]);
	print_op("rrr", s->ops[OP_RRR]);
	ft_putstr_fd("\n", 2);
}
