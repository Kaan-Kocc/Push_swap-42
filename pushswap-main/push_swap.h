/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:13:43 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 10:14:33 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>

# define STRAT_ADAPTIVE 0
# define STRAT_SIMPLE   1
# define STRAT_MEDIUM   2
# define STRAT_COMPLEX  3

# define OP_SA 0
# define OP_SB 1
# define OP_SS 2
# define OP_PA 3
# define OP_PB 4
# define OP_RA 5
# define OP_RB 6
# define OP_RR 7
# define OP_RRA 8
# define OP_RRB 9
# define OP_RRR 10

typedef struct s_array
{
	int	*array;
	int	size;
	int	capacity;
}	t_array;

typedef struct s_flags
{
	int	strategy;
	int	bench;
}	t_flags;

typedef struct s_stacks
{
	t_array	a;
	t_array	b;
	int		ops[11];
	int		total;
}	t_stacks;

char	**ft_split(char *str, char c);
int		parse_flags(int argc, char **argv, t_flags *flags);
int		is_valid_int(char *s);
int		has_duplicates(t_array *a);
int		ft_atoi(char *str);
int		parse_args(int argc, char **argv, t_array *a, t_flags *flags);
int		ft_strlen(char *str);
int		ft_strcmp(char *str1, char *str2);
char	*ft_strjoin_with_space(char *str1, char *str2);
void	free_splitted_result(char **str);
int		is_empty(char *s);

void	*ft_memmove(void *dst, void *src, int n);
void	print_operation(t_stacks *s, int op, char *name);
void	sa(t_stacks *s);
void	sb(t_stacks *s);
void	ss(t_stacks *s);
void	pa(t_stacks *s);
void	pb(t_stacks *s);
void	ra(t_stacks *s);
void	rb(t_stacks *s);
void	rr(t_stacks *s);
void	rra(t_stacks *s);
void	rrb(t_stacks *s);
void	rrr(t_stacks *s);

#endif
