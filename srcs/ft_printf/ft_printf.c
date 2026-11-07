/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 14:21:52 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/07 00:38:03 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include "ft_printf.h"
#include <unistd.h>

int		ft_vdprintf(int fd, const char *s, va_list ap);
int		ft_vprintf(const char *s, va_list ap);

int	ft_dprintf(int fd, const char *s, ...)
{
	int		len;

	va_list	ap;
	va_start(ap, s);
	len = ft_vdprintf(fd, s, ap);
	va_end(ap);
	return (len);
}

int ft_printf(const char *s, ...)
{
	int		len;

	va_list	ap;
	va_start(ap, s);
	len = ft_vprintf(s, ap);
	va_end(ap);
	return (len);
}
