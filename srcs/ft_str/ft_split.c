/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 18:12:44 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/14 02:39:23 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "libft.h"

static int	str_count_words(const char *s, char sep)
{
	int	count;
	int	is_sep;

	count = 0;
	is_sep = 1;
	if (!s)
		return (0);
	while (*s)
	{
		if (*s != sep && is_sep)
			count++;
		is_sep = *s == sep;
		s++;
	}
	return (count);
}

static void	free_str_array(char **strs)
{
	int	i;

	i = 0;
	while (strs[i])
	{
		free(strs[i]);
		i++;
	}
	free(strs);
}

static char	*put_next_str(char **arr, int i, const char *str, char c)
{
	int	count_next;

	while (*str && *str == c)
		str++;
	count_next = 0;
	while (str[count_next] && str[count_next] != c)
		count_next++;
	arr[i] = malloc(sizeof(char) * (count_next + 1));
	if (!arr[i])
	{
		free_str_array(arr);
		return (NULL);
	}
	ft_strlcpy(arr[i], str, count_next + 1);
	return ((char *)&str[count_next]);
}

char	**ft_split(char const *s, char c)
{
	char	**strs;
	int		str_count;
	int		i;

	if (!s)
		return (NULL);
	str_count = str_count_words(s, c);
	strs = ft_calloc(sizeof (char *), str_count + 1);
	if (!strs)
		return (NULL);
	i = 0;
	while (i < str_count && *s)
	{
		s = put_next_str(strs, i, s, c);
		if (!s)
			return (NULL);
		i++;
	}
	return (strs);
}
