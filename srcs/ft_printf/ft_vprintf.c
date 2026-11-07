/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_vprintf.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 22:30:53 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/07 01:01:23 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_vdprintf(int fd, const char *s, va_list ap)
{
	int				i;
	t_printf_ctx	context;

	i = 0;
	context.count = 0;
	context.size = -1;
	context.fd = fd;
	va_copy(context.ap, ap);
	while (s[i])
	{
		if (s[i] == '%' && s[i + 1])
		{
			ft_print_arg(s[i + 1], &context);
			i += 2;
		}
		else
			i += ft_print_regular(&s[i], &context);
	}
	return (context.count);
}

int ft_vprintf(const char *s, va_list ap)
{
	int	len;
	
	len = ft_vdprintf(1, s, ap);
	return (len);
}
