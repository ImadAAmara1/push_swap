/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   count_all_numbers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imamara <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 12:58:49 by imamara           #+#    #+#             */
/*   Updated: 2026/12/01 12:58:52 by imamara          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	count_all_numbers(int ac, char *av[], int index)
{
	int	i;
	int	total;
	int	counter;

	i = index;
	total = 0;
	while (i < ac)
	{
		counter = wordscounter(av[i], 32);
		if (counter == 0)
			return (-1);
		total += counter;
		i++;
	}
	if (total == 0)
		return (-1);
	return (total);
}
