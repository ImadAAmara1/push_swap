/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct_a.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imamara <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 11:52:37 by imamara           #+#    #+#             */
/*   Updated: 2026/12/06 11:52:39 by imamara          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_struct_a	*newstruct(int *content, t_data *data)
{
	t_struct_a	*new;

	new = (t_struct_a *)malloc(sizeof(t_struct_a));
	if (!new)
	{
		free(data->inputs);
		return (NULL);
	}
	new->content = content;
	new->next = NULL;
	return (new);
}

void	ft_lstadd_back(t_struct_a **lst, t_struct_a *new)
{
	t_struct_a	*curr;

	if (!lst || !new)
		return ;
	if (*lst == NULL)
	{
		new->next = *lst;
		*lst = new;
		return ;
	}
	curr = *lst;
	while (curr)
	{
		if (curr->next == NULL)
		{
			curr->next = new;
			return ;
		}
		curr = curr->next;
	}
}

void	fill_struct_a(t_data *data, t_struct_a **struct_a)
{
	int	i;
	
	i = 0;
	while (i < data->size)
	{
		ft_lstadd_back(struct_a, newstruct(&data->inputs[i], data));
		i++;
	}
}