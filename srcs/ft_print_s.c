/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_s.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 16:18:37 by kishino           #+#    #+#             */
/*   Updated: 2025/03/04 18:03:43 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

static size_t	string_size(const char *str, int precision)
{
	size_t	len;

	if (precision < 0)
		return (ft_strlen(str));
	len = 0;
	while (len < (size_t)precision && str[len])
		len++;
	return (len);
}

static void	text_field(t_output *out, t_format *spec, const char *str,
		size_t length)
{
	int	spaces;

	spaces = 0;
	if (length < (size_t)spec->width)
		spaces = spec->width - (int)length;
	if (!spec->left)
		ft_pad(out, spaces, ' ');
	ft_emit(out, str, length);
	if (spec->left)
		ft_pad(out, spaces, ' ');
}

void	ft_print_text(t_output *out, t_format *spec)
{
	const char	*str;
	char		ch;

	if (spec->type == 's')
	{
		str = va_arg(out->args, const char *);
		if (!str)
			str = "(null)";
		text_field(out, spec, str, string_size(str, spec->precision));
	}
	else
	{
		ch = '%';
		if (spec->type == 'c')
			ch = (unsigned char)va_arg(out->args, int);
		text_field(out, spec, &ch, 1);
	}
}
