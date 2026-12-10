/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imamara <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:24:20 by imamara           #+#    #+#             */
/*   Updated: 2026/12/08 14:24:22 by imamara          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

static int	ft_stack_size(t_struct *a)
{
	int	size;

	size = 0;
	if (!a)
		return (0);
	while (a)
	{
		size++;
		a = a->next;
	}
	return (size);
}

static int	ft_index(t_struct *a, t_struct *min)
{
	int	index;

	if (!a)
		return (-1);
	index = 0;
	while (a != min)
	{
		index++;
		a = a->next;
	}
	return (index);
}

static t_struct	*ft_min(t_struct **a)
{
	t_struct	*curr;
	t_struct	*min;

	curr = *a;
	min = *a;
	while (curr)
	{
		if (*(curr->content) < *(min->content))
			min = curr;
		curr = curr->next;
	}
	return (min);
}

static void	ft_clean(t_struct **a, t_struct *min)
{
	int			index;
	int			size;
	int			i;

	size = ft_stack_size(*a);
	index = ft_index(*a, min);
	i = 0;
	if (index <= size / 2)
	{
		while (i < index)
		{
			ra(a);
			i++;
		}
	}
	else
	{
		while (i < (size - index))
		{
			rra(a);
			i++;
		}
	}
}

void	simple(t_struct **a, t_struct **b)
{
	t_struct	*min;

	while (*a)
	{
		min = ft_min(a);
		ft_clean(a, min);
		pb(a, b);
	}
	while (*b)
		pa(a, b);
}
