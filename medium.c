/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imamara <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 17:37:11 by imamara           #+#    #+#             */
/*   Updated: 2026/12/11 17:37:14 by imamara          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

void	put_runk(t_struct *a)
{
	t_struct	*curr;
	t_struct	*tmp;
	int			rank;

	curr = a;
	while (curr)
	{
		rank = 0;
		tmp = a;
		while (tmp)
		{
			if (*(curr->content) > *(tmp->content))
				rank++;
			tmp = tmp->next;
		}
		curr->rank = rank;
		curr = curr->next;
	}
}

int	calculatechunks_size(t_data *data)
{
	int	size;
	int	i;

	size = data->size;
	if (size <= 0)
		return (0);
	i = 1;
	while (i * i <= size)
	{
		if (i * i == size)
			return (i);
		i++;
	}
	return (i);
}

int	iterate_struct(t_struct *a, int min, int max)
{
	int	index;
	int	total_size;
	int	cost;
	int	min_cost;
	int	best_index;

	index = 0;
	total_size = struct_size(a);
	cost = 0;
	min_cost = total_size;
	best_index = -1;
	while (a)
	{
		if (a->rank >= min && a->rank <= max)
		{
			if (index <= total_size / 2)
				cost = index;
			else
				cost = (total_size - index);
			if (min_cost > cost)
			{
				min_cost = cost;
				best_index = index;
			}
			printf("Rank == %d || Index == %d || Cost == %d || Min cost == %d
					|| Best Index == %
							d\n ", a->rank, index, cost, min_cost,
							best_index);
		}
		index++;
		a = a->next;
	}
	return (best_index);
}

void	medium(t_struct *a, t_struct *b, t_data *data)
{
	int	size;
	int	min;
	int	max;
	int	best_index;

	(void)b;
	size = calculatechunks_size(data);
	min = 0;
	max = min + size - 1;
	best_index = iterate_struct(a, min, max);
	if (best_index == -1)
		retrun ;
	
}
