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

static void	handle_error(void)
{
	write(2, "Error\n", 6);
	exit(1);
}

static void	initialized_data(t_data *data)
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
	t_struct	*struct_a;
	t_struct	*struct_b;
	int			parsing_result;
	int			returnfill;
	int			returncheck;
	int			return_struct_a;
	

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
	struct_a = NULL;
	return_struct_a = fill_struct_a(&data, &struct_a);
	put_runk(struct_a);
	if (return_struct_a == 1)
	{
		free(data.inputs);
		handle_error();
	}
	struct_b = NULL;
	medium(struct_a, struct_b, &data);
	// while (struct_a)
	// {
	// 	printf("%d\n", struct_a->rank);
	// 	struct_a = struct_a->next;
	// }
	// sqrt = calculatechunks_size(&data);
	// printf("SQRT = %d\n", sqrt);
	return (0);
}
