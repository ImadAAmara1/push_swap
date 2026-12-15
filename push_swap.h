/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imamara <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 16:11:27 by imamara           #+#    #+#             */
/*   Updated: 2026/11/29 16:12:18 by imamara          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>

typedef struct s_data
{
	int				strategy;
	int				bench;
	int				index;
	int				*inputs;
	int				size;

}					t_data;

typedef struct s_struct
{
	int				*content;
	int				rank;
	struct s_struct	*next;
}					t_struct;

int					parsing_to_struct(int ac, char *av[], t_data *data);
int					fill_inputs(int ac, char *av[], t_data *data);
int					count_all_numbers(int ac, char *av[], int index);
char				**ft_split(char *s, int c);
size_t				wordscounter(char *s, int c);
int					parse_split(char **split, t_data *data, int *k);
void				free_split(char **tab);
int					atoi_push_swap(char *s, int *error);
int					checkduplicatevalues(t_data *data);
int					fill_struct_a(t_data *data, t_struct **struct_a);
void				sa(t_struct **head);
void				sb(t_struct **head);
void				ss(t_struct **a, t_struct **b);
void				pa(t_struct **head_a, t_struct **head_b);
void				pb(t_struct **head_a, t_struct **head_b);
void				ra(t_struct **head);
void				rb(t_struct **head);
void				rr(t_struct **a, t_struct **b);
void				rra(t_struct **head);
void				rrb(t_struct **head);
double				disorder(t_data *data);
void				simple(t_struct **a, t_struct **b);
void				medium(t_struct *a, t_struct *b, t_data *data);
int					struct_size(t_struct *a);
void				print_operations(char *operation);
void				put_runk(t_struct *a);
int					calculatechunks_size(t_data *data);

#endif