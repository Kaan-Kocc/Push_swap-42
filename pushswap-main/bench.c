/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:05:28 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 16:22:34 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include "push_swap.h"

void	ft_putstr_fd(char *s, int fd)
{
	if (s)
		write(fd, s, ft_strlen(s));
}

void	ft_putnbr_fd(long n, int fd)
{
	char	c;

	if (n < 0)
	{
		write(fd, "-", 1);
		n = -n;
	}
	if (n >= 10)
		ft_putnbr_fd(n / 10, fd);
	c = '0' + (n % 10);
	write(fd, &c, 1);
}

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

void	print_bench(t_stacks *s, t_flags *flags, double disorder)
{
	static char	*names[OP_COUNT] = {"sa", "sb", "ss", "pa", "pb", "ra",
		"rb", "rr", "rra", "rrb", "rrr"};
	int			i;

	if (!flags->bench)
		return ;
	ft_putstr_fd("[bench] disorder: ", 2);
	print_percent(disorder);
	ft_putstr_fd("\n[bench] strategy: ", 2);
	ft_putstr_fd(strategy_name(flags->strategy), 2);
	ft_putstr_fd(" / ", 2);
	ft_putstr_fd(complexity_of(flags->strategy, disorder), 2);
	ft_putstr_fd("\n[bench] total_ops: ", 2);
	ft_putnbr_fd(s->total, 2);
	i = 0;
	while (i < OP_COUNT)
	{
		ft_putstr_fd("\n[bench] ", 2);
		ft_putstr_fd(names[i], 2);
		ft_putstr_fd(": ", 2);
		ft_putnbr_fd(s->ops[i++], 2);
	}
	ft_putstr_fd("\n", 2);
}
