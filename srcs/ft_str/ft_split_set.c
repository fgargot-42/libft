/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_set.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 01:50:18 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/14 02:47:24 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "libft.h"

static int	str_count_words(char const *str, char const *set)
{
	int	count;
	int	is_sep;
	int is_in_set;

	count = 0;
	is_sep = 1;
	if (!str)
		return (0);
	while (*str)
	{
		is_in_set = ft_strchr(set, *str) != 0;
		if (!is_in_set && is_sep)
			count++;
		is_sep = is_in_set;
		str++;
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

static char	*put_next_str(char **arr, int i, char const *str, char const *set)
{
	int	count_next;

	while (*str && ft_strchr(set, *str))
		str++;
	count_next = 0;
	while (str[count_next] && !ft_strchr(set, str[count_next]))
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

char **ft_split_set(char const *str, char const *set)
{
	char	**strs;
	int		str_count;
	int		i;

	if (!str)
		return (NULL);
	str_count = str_count_words(str, set);
	strs = ft_calloc(sizeof (char *), str_count + 1);
	if (!strs)
		return (NULL);
	i = 0;
	while (i < str_count && *str)
	{
		str = put_next_str(strs, i, str, set);
		if (!str)
			return (NULL);
		i++;
	}
	return (strs);
}
