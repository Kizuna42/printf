/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 15:47:15 by kishino           #+#    #+#             */
/*   Updated: 2025/03/04 18:01:49 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <limits.h>
# include <stdarg.h>
# include <stdint.h>
# include <unistd.h>
# include "libft.h"

typedef struct s_output
{
	va_list		args;
	int			count;
}	t_output;

typedef struct s_format
{
	int			left;
	int			zero;
	int			plus;
	int			space;
	int			alternate;
	int			width;
	int			precision;
	char		type;
}	t_format;

typedef struct s_number
{
	const char	*prefix;
	char		*digits;
	int			length;
	int			zeros;
}	t_number;

int				ft_printf(const char *fmt, ...);
const char		*ft_parse(t_output *out, t_format *spec, const char *fmt);
void			ft_emit(t_output *out, const char *data, size_t length);
void			ft_pad(t_output *out, int count, char fill);
void			ft_print_text(t_output *out, t_format *spec);
void			ft_print_number(t_output *out, t_format *spec);

#endif
