/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_a.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imamara <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:31:06 by imamara           #+#    #+#             */
/*   Updated: 2026/12/07 13:31:09 by imamara          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	checksize(t_struct *head)
{
	int	size;

	size = 0;
	while (head)
	{
		head = head->next;
		size++;
		if (size >= 2)
			return (2);
	}
	if (size == 1)
		return (1);
	return (0);
}

void	sa(t_struct **head)
{
	t_struct	*curr;
	t_struct	*tmp1;
	t_struct	*tmp2;
	int			size;

	if (!head)
		return ;
	size = checksize(*head);
	if (size == 0 || size == 1)
		return ;
	curr = *head;
	tmp1 = curr->next;
	tmp2 = tmp1->next;
	*head = tmp1;
	tmp1->next = curr;
	curr->next = tmp2;
}

static void	add_front(t_struct **head, t_struct *new)
{
	if (!head || !new)
		return ;
	new->next = *head;
	*head = new;
}

void	pa(t_struct **head_a, t_struct **head_b)
{
	int			size;
	t_struct	*curr;
	t_struct	*tmp;

	size = checksize(*head_b);
	if (size == 0)
		return ;
	curr = *head_b;
	tmp = curr->next;
	add_front(head_a, *head_b);
	*head_b = tmp;
}

void	ra(t_struct **head)
{
	t_struct	*curr;
	t_struct	*tmp;
	t_struct	*tmp1;
	int			size;

	if (!head)
		return ;
	size = checksize(*head);
	if (size == 0 || size == 1)
		return ;
	curr = *head;
	tmp1 = *head;
	tmp = curr->next;
	while (curr)
	{
		if (curr->next == NULL)
		{
			curr->next = *head;
			*head = tmp;
			tmp1->next = NULL;
			return ;
		}
		curr = curr->next;
	}
}

void	rra(t_struct **head)
{
	t_struct	*curr;
	t_struct	*tmp;
	t_struct	*tmp1;
	int			size;

	if (!head)
		return ;
	size = checksize(*head);
	if (size == 0 || size == 1)
		return ;
	curr = *head;
	tmp = *head;
	while (curr)
	{
		if (curr->next == NULL)
		{
			*head = curr;
			curr->next = tmp;
			tmp1->next = NULL;
			return ;
		}
		tmp1 = curr;
		curr = curr->next;
	}
}
