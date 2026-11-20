/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 18:51:53 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/20 19:09:08 by fgargot          ###   ########.fr       */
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

void	ft_convert_c(t_printf_ctx *context);
void	ft_convert_s(t_printf_ctx *context);
void	ft_convert_p(t_printf_ctx *context);
void	ft_convert_d(t_printf_ctx *context);
void	ft_convert_i(t_printf_ctx *context);
void	ft_convert_u(t_printf_ctx *context);
void	ft_convert_xlower(t_printf_ctx *context);
void	ft_convert_xupper(t_printf_ctx *context);
void	ft_convert_f(t_printf_ctx *context);
char	*ft_itoa_hex(long nb);
void	ft_print_arg(char convert, t_printf_ctx *context);
int		ft_print_regular(const char *s, t_printf_ctx *context);

#endif
