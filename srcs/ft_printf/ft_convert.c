/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_convert.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 16:56:08 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/07 00:39:03 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdarg.h>
#include <unistd.h>
#include "libft.h"
#include "ft_printf.h"

static char	*ft_ptrtoa(void *p)
{
	unsigned long	ptrnb;
	char			*s;
	char			c;
	size_t			i;

	ptrnb = (unsigned long)p;
	s = malloc(sizeof(char) * (sizeof(ptrnb) * 2 + 1));
	if (!s)
		return (NULL);
	i = 0;
	while (i < sizeof(ptrnb) * 2)
	{
		c = ptrnb >> (((sizeof(ptrnb) * 2) - 1 - i) * 4) & 0xf;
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

void	ft_print_c(t_printf_ctx *context)
{
	char	c;

	c = va_arg(context->ap, int);
	context->count += write(context->fd, &c, 1);
}

void	ft_print_s(t_printf_ctx *context)
{
	char	*s;

	s = va_arg(context->ap, char *);
	if (!s)
		context->count += write(context->fd, "(null)", 6);
	else
		context->count += write(context->fd, s, ft_strlen(s));
}

void	ft_print_p(t_printf_ctx *context)
{
	void	*p;
	int		i;
	char	*res;

	p = va_arg(context->ap, void *);
	if (!p)
	{
		context->count += write(context->fd, "(nil)", 5);
		return ;
	}
	context->count += write(context->fd, "0x", 2);
	res = ft_ptrtoa(p);
	i = 0;
	while (res[i] && res[i] == '0')
		i++;
	context->count += write(context->fd, &res[i], ft_strlen(&res[i]));
	free(res);
}
