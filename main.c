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
#include <stdio.h>

void	handle_error(void)
{
	write(2, "Error\n", 6);
	exit(1);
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
	t_data		data;
	t_struct_a	*struct_a;
	int			parsing_result;
	int			returnfill;
	int			returncheck;

	if (av[1] == NULL)
		return (0);
	initialized_data(&data);
	parsing_result = parsing_to_struct(ac, av, &data);
	if (parsing_result == 1)
		handle_error();
	returnfill = fill_inputs(ac, av, &data);
	if (returnfill != 0)
		handle_error();
	returncheck = checkduplicatevalues(&data);
	if (returncheck != 0)
		handle_error();
	fill_struct_a(&data, struct_a);
	printf("%d\n", struct_a->content);
	return (0);
}
