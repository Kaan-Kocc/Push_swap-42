/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:13:43 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 16:22:15 by kkoc             ###   ########.fr       */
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
# define OP_COUNT 11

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
	int		ops[OP_COUNT];
	int		total;
}	t_stacks;

/* arg.c */
void	free_split(char **split);
void	parse_args(int ac, char **av, t_stacks *s, t_flags *flags);
void	err_exit(t_stacks *s, char **split);

/* pars.c  */
void	handle_token(char *token, t_stacks *s, t_flags *flags, char **split);
int		parse_flag(char *arg, t_flags *flags);

/* push_swap_utils.c */
int		ft_strlen(char *str);
int		ft_strcmp(char *str1, char *str2);
char	*ft_substr(char const *s, size_t start, size_t len);

/* ft_split.c */
char	**ft_split(char const *s, char c);

/* normalize.c (new) */
void	normalize(t_array *a);

/* strategy.c (new) */
void	run_strategy(t_stacks *s, t_flags *flags);

/* bench.c (new) */
void	print_bench(t_stacks *s, t_flags *flags, double disorder);
void	ft_putstr_fd(char *s, int fd);
void	ft_putnbr_fd(long n, int fd);

/* order.c */
int		is_sorted(t_array *a);
double	compute_disorder(t_array *a);
void	sort_adaptive(t_stacks *s);

/* sorting algorithms */
void	sort_simple(t_stacks *s);
void	sort_medium(t_stacks *s);
void	sort_complex(t_stacks *s);

/* moves/moves_utils.c */
void	*ft_memmove(void *dest, const void *src, size_t n);
void	display_move(t_stacks *s, int count, char *move);
void	push(t_array *dst, t_array *src);
void	rotate(t_array *a);
void	swap(t_array *a);

/* moves/swaps.c */
void	sa(t_stacks *s);
void	sb(t_stacks *s);
void	ss(t_stacks *s);

/* moves/pushes.c */
void	pa(t_stacks *s);
void	pb(t_stacks *s);

/* moves/rotates.c */
void	ra(t_stacks *s);
void	rb(t_stacks *s);
void	rr(t_stacks *s);

/* moves/reverse_rotates.c */
void	rra(t_stacks *s);
void	rrb(t_stacks *s);
void	rrr(t_stacks *s);

#endif