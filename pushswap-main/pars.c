/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:13:22 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 16:40:57 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	parse_flag(char *arg, t_flags *flags)
{
	if (ft_strcmp(arg, "--simple") == 0)
		flags->strategy = STRAT_SIMPLE;
	else if (ft_strcmp(arg, "--medium") == 0)
		flags->strategy = STRAT_MEDIUM;
	else if (ft_strcmp(arg, "--complex") == 0)
		flags->strategy = STRAT_COMPLEX;
	else if (ft_strcmp(arg, "--adaptive") == 0)
		flags->strategy = STRAT_ADAPTIVE;
	else if (ft_strcmp(arg, "--bench") == 0)
		flags->bench = 1;
	else
		return (0);
	return (1);
}

static int	parse_int(char *str, int *out)
{
	long	res;
	int		sign;
	int		i;

	res = 0;
	sign = 1;
	i = 0;
	if (str[i] == '+' || str[i] == '-')
		if (str[i++] == '-')
			sign = -1;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		res = res * 10 + (str[i++] - '0');
		if ((sign == 1 && res > 2147483647)
			|| (sign == -1 && res > 2147483648))
			return (0);
	}
	*out = (int)(res * sign);
	return (1);
}

static int	is_duplicate(t_array *a, int num)
{
	int	i;

	i = 0;
	while (i < a->size)
	{
		if (a->array[i] == num)
			return (1);
		i++;
	}
	return (0);
}

static void	append_a(t_stacks *s, int num, char **split)
{
	if (is_duplicate(&s->a, num))
		err_exit(s, split);
	s->a.array[s->a.size] = num;
	s->a.size++;
}

void	handle_token(char *token, t_stacks *s, t_flags *flags, char **split)
{
	int	num;

	if (parse_flag(token, flags))
		return ;
	if (!parse_int(token, &num))
		err_exit(s, split);
	append_a(s, num, split);
}
