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
	int					strategy;
	int					bench;
	int					index;
	int					*inputs;
	int					size;

}						t_data;

typedef struct s_struct_a
{
	int					*content;
	struct s_struct_a	*next;
}						t_struct_a;

int						parsing_to_struct(int ac, char *av[], t_data *data);
int						ft_strcmp(char *s1, char *s2);
int						atoi_push_swap(char *s, int *error);
char					**ft_split(char *s, int c);
size_t					wordscounter(char *s, int c);
int						count_all_numbers(int ac, char *av[], int index);
int						fill_inputs(int ac, char *av[], t_data *data);
void					free_split(char **tab);
int						parse_split(char **split, t_data *data, int *k);
int						checkduplicatevalues(t_data *data);
t_struct_a				*newstruct(int *content, t_data *data);
void					ft_lstadd_back(t_struct_a **lst, t_struct_a *new);
void					fill_struct_a(t_data *data, t_struct_a **struct_a);

#endif