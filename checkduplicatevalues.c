/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checkduplicatevalues.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imamara <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 15:08:00 by imamara           #+#    #+#             */
/*   Updated: 2026/12/04 15:08:03 by imamara          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	checkduplicatevalues(t_data *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < data->size)
	{
		j = i + 1;
		while (j < data->size)
		{
			if (data->inputs[i] == data->inputs[j])
			{
				free(data->inputs);
				return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}
