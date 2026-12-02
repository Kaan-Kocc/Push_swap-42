/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arg.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:12:57 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 10:15:15 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include  "push_swap.h"

void	free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

void	parse_args(int ac, char **av, t_stacks *s, t_flags *flags)
{
	char	**split;
	int		i;
	int		j;

	i = 1;
	while (i < ac)
	{
		if (!av[i][0])
			err_exit(s, NULL);
		split = ft_split(av[i], ' ');
		if (!split || !split[0])
			err_exit(s, split);
		j = 0;
		while (split[j])
		{
			handle_token(split[j], s, flags, split);
			j++;
		}
		free_split(split);
		i++;
	}
}

void	err_exit(t_stacks *s, char **split)
{
	free_split(split);
	if (s && s->a.array)
		free(s->a.array);
	if (s && s->b.array)
		free(s->b.array);
	write(2, "Error\n", 6);
	exit(1);
}
