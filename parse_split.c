/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_split.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imamara <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 17:47:58 by imamara           #+#    #+#             */
/*   Updated: 2026/12/03 17:48:04 by imamara          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	parse_split(char **split, t_data *data, int *k)
{
	int	i;
	int	error;
	int	number;

	i = 0;
	while (split[i])
	{
		error = 0;
		number = atoi_push_swap(split[i], &error);
		if (error == 1)
		{
			free_split(split);
			return (1);
		}
		data->inputs[*k] = number;
		(*k)++;
		i++;
	}
	free_split(split);
	return (0);
}
