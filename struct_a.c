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

static t_struct	*newstruct(int *content)
{
	t_struct	*new;

	new = (t_struct *)malloc(sizeof(t_struct));
	if (!new)
		return (NULL);
	new->content = content;
	new->rank = -1;
	new->next = NULL;
	return (new);
}

static void	ft_lstadd_back(t_struct **lst, t_struct *new)
{
	t_struct	*curr;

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

int	fill_struct_a(t_data *data, t_struct **struct_a)
{
	int			i;
	t_struct	*new;
	t_struct	*curr;
	t_struct	*tmp;

	i = 0;
	while (i < data->size)
	{
		new = newstruct(&data->inputs[i]);
		if (!new)
		{
			curr = *struct_a;
			while (curr)
			{
				tmp = curr->next;
				free(curr);
				curr = tmp;
			}
			*struct_a = NULL;
			return (1);
		}
		ft_lstadd_back(struct_a, new);
		i++;
	}
	return (0);
}
