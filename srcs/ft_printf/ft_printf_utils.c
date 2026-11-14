/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 02:53:21 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/14 02:53:47 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include "ft_printf.h"

int	ft_print_regular(const char *s, t_printf_ctx *context)
{
	size_t	len;

	len = 0;
	while (s[len] && s[len] != '%')
		len++;
	context->count += write(context->fd, s, len);
	return (len);
}

char	*ft_itoa_hex(long nb)
{
	char	*s;
	char	c;
	size_t	i;

	s = malloc(sizeof(char) * (sizeof(nb) * 2 + 1));
	if (!s)
		return (NULL);
	i = 0;
	while (i < sizeof(nb) * 2)
	{
		c = nb >> (((sizeof(nb) * 2) - 1 - i) * 4) & 0xf;
		if (c >= 10)
			c += 'a' - 10;
		else
			c += '0';
		s[i] = c;
		i++;
	}
	s[i] = 0;
	return (s);
}

void	ft_print_arg(char convert, t_printf_ctx *context)
{
	if (convert == 'c')
		ft_print_c(context);
	else if (convert == 's')
		ft_print_s(context);
	else if (convert == 'p')
		ft_print_p(context);
	else if (convert == 'd')
		ft_print_d(context);
	else if (convert == 'i')
		ft_print_i(context);
	else if (convert == 'u')
		ft_print_u(context);
	else if (convert == 'x')
		ft_print_xlower(context);
	else if (convert == 'X')
		ft_print_xupper(context);
	else
	{
		write(context->fd, "%", 1);
		context->count++;
	}
}
