/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_to_struct.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imamara <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 18:11:25 by imamara           #+#    #+#             */
/*   Updated: 2026/11/30 18:11:34 by imamara          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

int	parsing_to_struct(int ac, char *av[], t_data *data)
{
	int	i;

	i = 1;
	while (i < ac)
	{
		if (ft_strcmp(av[i], "--simple") == 0)
		{
			if (data->strategy != 0)
				return (1);// --simple --medium =>  1 -> error 
			data->strategy = 1;
		}
		else if (ft_strcmp(av[i], "--medium") == 0)
		{
			if (data->strategy != 0)
				return (1);
			data->strategy = 2;
		}
		else if (ft_strcmp(av[i], "--complex") == 0)
		{
			if (data->strategy != 0)
				return (1);
			data->strategy = 3;
		}
		else if (ft_strcmp(av[i], "--adaptive") == 0)
		{
			if (data->strategy != 0)
				return (1);
			data->strategy = 4;
		}
		else if (ft_strcmp(av[i], "--bench") == 0)
		{
			if (data->bench != 0)
				return (1); // --bench --bench = > error 
			data->bench = 1;
		}
		else
			break ;
		i++;
	}
	if (data->strategy == 0)
		data->strategy = 4;
	data->index = i;/// --simple --bench 
	if (av[data->index] == NULL)
		return (1);
	return (0);
}
