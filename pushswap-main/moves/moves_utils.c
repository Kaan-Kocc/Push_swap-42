/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:12:38 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/02 16:36:47 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	size_t		i;
	char		*p;
	const char	*s;

	if (!dest || !src)
		return (NULL);
	p = (char *)dest;
	s = (const char *)src;
	i = 0;
	if (s < p)
		while (n-- > 0)
			p[n] = s[n];
	else
	{
		while (i < n)
		{
			p[i] = s[i];
			i++;
		}
	}
	return (dest);
}

void	display_move(t_stacks *s, int count, char *move)
{
	write(1, move, ft_strlen(move));
	write(1, "\n", 1);
	s->ops[count]++;
	s->total++;
}

void	push(t_array *dst, t_array *src)
{
	int	tmp;

	if (!src || !dst || src->size <= 0 || dst->size >= dst->capacity)
		return ;
	tmp = src->array[0];
	if (src->size > 1)
		ft_memmove(&src->array[0], &src->array[1],
			sizeof(int) * (src->size - 1));
	src->size--;
	if (dst->size > 0)
		ft_memmove(&dst->array[1], &dst->array[0], sizeof(int) * dst->size);
	dst->array[0] = tmp;
	dst->size++;
}

void	rotate(t_array *a)
{
	int	tmp;

	if (a->size < 2)
		return ;
	tmp = a->array[0];
	ft_memmove(&a->array[0], &a->array[1], sizeof(int) * (a->size - 1));
	a->array[a->size - 1] = tmp;
}

void	swap(t_array *a)
{
	int	tmp;

	if (a->size < 2)
		return ;
	tmp = a->array[0];
	a->array[0] = a->array[1];
	a->array[1] = tmp;
}
