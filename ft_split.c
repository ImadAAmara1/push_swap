/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imamara <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 20:36:06 by imamara           #+#    #+#             */
/*   Updated: 2026/11/25 20:41:01 by imamara          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

static void	ft_free(char **s, size_t index)
{
	size_t	i;

	i = 0;
	while (i < index)
	{
		free(s[i]);
		i++;
	}
	free(s);
}

static size_t	ft_strlen(char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

static char	*ft_substr(char *s, size_t start, size_t len)
{
	char	*substring;
	size_t	size;
	size_t	i;

	size = ft_strlen(s);
	if (start >= size)
		len = 0;
	else if (len > size - start)
		len = size - start;
	substring = malloc(len + 1);
	if (!substring)
		return (NULL);
	i = 0;
	while (i < len)
	{
		substring[i] = s[start + i];
		i++;
	}
	substring[i] = '\0';
	return (substring);
}

size_t	wordscounter(char *s, int c)
{
	size_t	i;
	size_t	counter;

	i = 0;
	counter = 0;
	while (s[i])
	{
		if ((i == 0 || s[i - 1] == c) && s[i] != c)
			counter++;
		i++;
	}
	return (counter);
}

char	**ft_split(char *s, int c)
{
	char	**splitings;
	size_t	counter;
	size_t	i;
	size_t	j;
	size_t	k;

	if (!s)
		return (NULL);
	counter = wordscounter(s, c);
	splitings = malloc((counter + 1) * sizeof(char *));
	if (!splitings)
		return (NULL);
	i = 0;
	j = 0;
	while (i < counter)
	{
		while (s[j] && s[j] == c)
			j++;
		k = j;
		while (s[j] && s[j] != c)
			j++;
		splitings[i] = ft_substr(s, k, j - k);
		if (!splitings[i])
		{
			ft_free(splitings, i);
			return (NULL);
		}
		i++;
	}
	splitings[i] = NULL;
	return (splitings);
}
