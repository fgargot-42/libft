/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft_array.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 22:44:06 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/27 16:53:49 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_ARRAY_H
# define LIBFT_ARRAY_H

typedef struct s_array
{
	void	**array;
	size_t	len;
	size_t	size;
}	t_array;

// t_array

t_array	ft_arraynew(void);
void	ft_array_sort(t_array arr, int (*cmp)(void*, void*),
			void (*del)(void*));
void	ft_arrayclear(t_array *arr, void (*del)(void*));
void	ft_arrayadd_back(t_array *array, void *elem, void (*del)(void *));
void	ft_arrayadd_sort(t_array *array, void *elem, int (*cmp)(void *, void *),
			void (*del)(void *));
t_array	ft_arraydup(t_array src, void (*dup)(void**, void*));
ssize_t	ft_arrayget_index(t_array arr, void *elem);
t_array	ft_array_map(t_array arr, void *(*f)(void *), void (*del)(void *));
t_array	ft_array_filter(t_array arr, int (*f)(void *), void (*del)(void *));

#endif
