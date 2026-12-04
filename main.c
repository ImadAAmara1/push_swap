/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imamara <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 13:49:24 by imamara           #+#    #+#             */
/*   Updated: 2026/12/04 13:49:27 by imamara          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	handle_error(void)
{
	write(2, "Error\n", 6);
	return (0);
}

void	initialized_data(t_data *data)
{
	data->strategy = 0;
	data->bench = 0;
	data->index = 0;
	data->inputs = NULL;
	data->size = 0;
}

int	main(int ac, char *av[])
{
	t_data	data;
	int		parsing_result;
	int		returnfill;
	int		returncheck;

	initialized_data(&data);
	parsing_result = parsing_to_struct(ac, av, &data);
	if (parsing_result == 1)
		return (handle_error());
	else if (parsing_result == 2)
	{
	}
	returnfill = fill_inputs(ac, av, &data);
	if (returnfill != 0)
		return (handle_error());
	returncheck = checkduplicatevalues(&data);
	if (returncheck != 0)
		return (handle_error());
	return (0);
}
