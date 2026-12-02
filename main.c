/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:13:05 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 16:51:04 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	max_tokens(int ac, char **av)
{
	int	i;
	int	cap;

	i = 1;
	cap = 0;
	while (i < ac)
		cap += (ft_strlen(av[i++]) + 1) / 2;
	return (cap);
}

static void	init_data(t_stacks *s, t_flags *flags, int ac, char **av)
{
	int	cap;
	int	i;

	cap = max_tokens(ac, av);
	s->a.array = malloc(sizeof(int) * (cap + 1));
	s->b.array = malloc(sizeof(int) * (cap + 1));
	if (!s->a.array || !s->b.array)
		err_exit(s, NULL);
	s->a.size = 0;
	s->b.size = 0;
	s->total = 0;
	i = 0;
	while (i < OP_COUNT)
		s->ops[i++] = 0;
	flags->strategy = STRAT_ADAPTIVE;
	flags->bench = 0;
}

int	main(int ac, char **av)
{
	t_stacks	s;
	t_flags		flags;
	double		disorder;

	if (ac == 1)
		return (0);
	s.a.array = NULL;
	s.b.array = NULL;
	init_data(&s, &flags, ac, av);
	parse_args(ac, av, &s, &flags);
	s.a.capacity = s.a.size;
	s.b.capacity = s.a.size;
	if (!normalize(&s.a))
		err_exit(&s, NULL);
	disorder = compute_disorder(&s.a);
	run_strategy(&s, &flags);
	print_bench(&s, &flags, disorder);
	free(s.a.array);
	free(s.b.array);
	return (0);
}
