/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/03/10 21:20:56 by malatini          #+#    #+#             */
/*   Updated: 2023/10/01 22:43:16 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"
#include <errno.h>

void	pf_write(t_output *out, const char *s, size_t n)
{
	ssize_t	written;

	if (out->count < 0)
		return ;
	if (n > (size_t)(INT_MAX - out->count))
	{
		out->count = -1;
		return ;
	}
	while (n)
	{
		written = write(1, s, n);
		if (written < 0 && errno == EINTR)
			continue ;
		if (written <= 0)
		{
			out->count = -1;
			return ;
		}
		out->count += written;
		s += written;
		n -= written;
	}
}

void	pf_pad(t_output *out, char c, int n)
{
	char	block[128];
	int		i;

	if (n <= 0 || out->count < 0)
		return ;
	i = 0;
	while (i < 128)
		block[i++] = c;
	while (n > 128 && out->count >= 0)
	{
		pf_write(out, block, 128);
		n -= 128;
	}
	pf_write(out, block, n);
}
