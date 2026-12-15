/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_operations.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imamara <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 10:32:23 by imamara           #+#    #+#             */
/*   Updated: 2026/12/14 10:32:25 by imamara          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	print_operations(char *operation)
{
	int	i;

	i = 0;
	while (operation[i])
	{
		write(1, &operation[i], 1);
		i++;
	}
	write(1, "\n", 1);
}
