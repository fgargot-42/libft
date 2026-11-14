/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 18:51:53 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/14 02:55:06 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <sys/types.h>

typedef struct s_printf_ctx
{
	int		fd;
	ssize_t	count;
	ssize_t	size;
	va_list	ap;
}	t_printf_ctx;

void	ft_print_c(t_printf_ctx *context);
void	ft_print_s(t_printf_ctx *context);
void	ft_print_p(t_printf_ctx *context);
void	ft_print_d(t_printf_ctx *context);
void	ft_print_i(t_printf_ctx *context);
void	ft_print_u(t_printf_ctx *context);
void	ft_print_xlower(t_printf_ctx *context);
void	ft_print_xupper(t_printf_ctx *context);
char	*ft_itoa_hex(long nb);
void	ft_print_arg(char convert, t_printf_ctx *context);
int		ft_print_regular(const char *s, t_printf_ctx *context);

#endif
