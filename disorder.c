/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imamara <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 11:30:34 by imamara           #+#    #+#             */
/*   Updated: 2026/12/08 11:30:36 by imamara          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	disorder(t_data *data)
{
	int		i;
	int		j;
	double	total_pairs;
	double	mistakes;

	i = 0;
	total_pairs = 0;
	mistakes = 0;
	if (data->size == 0 || data->size == 1)
		return (-1);
	while (i < data->size)
	{
		j = i + 1;
		while (j < data->size)
		{
			total_pairs++;
			if (data->inputs[i] > data->inputs[j])
				mistakes++;
			j++;
		}
		i++;
	}
	return (mistakes / total_pairs);
}
