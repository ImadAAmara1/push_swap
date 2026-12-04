/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_inputs.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imamara <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 14:02:50 by imamara           #+#    #+#             */
/*   Updated: 2026/12/01 14:02:52 by imamara          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	fill_inputs(int ac, char *av[], t_data *data)
{
	int		i;
	char	**split;
	int		returnedvalue;
	int		k;

	data->size = count_all_numbers(ac, av, data->index);
	if (data->size == -1)
		return (1);
	data->inputs = malloc(data->size * (sizeof(int)));
	if (!(data->inputs))
		return (1);
	i = data->index;
	k = 0;
	while (i < ac)
	{
		split = ft_split(av[i], 32);
		if (!split)
		{
			free(data->inputs);
			return (1);
		}
		returnedvalue = parse_split(split, data, &k);
		if (returnedvalue != 0)
		{
			free(data->inputs);
			return (1);
		}
		i++;
	}
	return (0);
}
