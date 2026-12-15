/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kishino <kishino@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 16:22:47 by kishino           #+#    #+#             */
/*   Updated: 2025/02/09 18:24:08 by kishino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

void	ft_emit(t_output *out, const char *data, size_t length)
{
	ssize_t	written;

	if (out->count < 0 || length > (size_t)(INT_MAX - out->count))
	{
		out->count = -1;
		return ;
	}
	while (length)
	{
		written = write(1, data, length);
		if (written <= 0)
		{
			out->count = -1;
			return ;
		}
		data += written;
		length -= written;
		out->count += (int)written;
	}
}

void	ft_pad(t_output *out, int count, char fill)
{
	char	block[64];
	int		chunk;

	if (count <= 0 || out->count < 0)
		return ;
	if (count > INT_MAX - out->count)
	{
		out->count = -1;
		return ;
	}
	ft_memset(block, fill, sizeof(block));
	while (count > 0 && out->count >= 0)
	{
		chunk = count;
		if ((size_t)chunk > sizeof(block))
			chunk = sizeof(block);
		ft_emit(out, block, chunk);
		count -= chunk;
	}
}
