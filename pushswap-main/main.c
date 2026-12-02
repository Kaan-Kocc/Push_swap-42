/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:13:05 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 10:13:06 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "push_swap.h"

static void	init_data(t_stacks *s, t_flags *flags, int ac)
{
	int	cap;

	cap = ac - 1;
	s->a.array = malloc(sizeof(int) * (cap + 1));
	s->b.array = malloc(sizeof(int) * (cap + 1));
	if (!s->a.array || !s->b.array)
		err_exit(s, NULL);
	s->a.size = 0;
	s->a.capacity = cap;
	s->b.size = 0;
	s->b.capacity = cap;
	s->total = 0;
	flags->strategy = STRAT_ADAPTIVE;
	flags->bench = 0;
}

int	main(int ac, char **av)
{
	t_stacks	s;
	t_flags		flags;

	if (ac == 1)
		return (0);
	s.a.array = NULL;
	s.b.array = NULL;
	init_data(&s, &flags, ac);
	parse_args(ac, av, &s, &flags);
	free(s.a.array);
	free(s.b.array);
	return (0);
}