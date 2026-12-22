/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   type_s.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/03/13 10:22:26 by malatini          #+#    #+#             */
/*   Updated: 2023/10/07 18:09:19 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"

void	pf_text(t_output *out, t_format *f, const char *s, int len)
{
	if (f->width > INT_MAX - out->count || len > INT_MAX - out->count)
	{
		out->count = -1;
		return ;
	}
	if (!f->left)
		pf_pad(out, ' ', f->width - len);
	pf_write(out, s, len);
	if (f->left)
		pf_pad(out, ' ', f->width - len);
}

void	pf_string(t_output *out, t_format *f, const char *s)
{
	int	len;

	if (!s)
	{
		s = "(null)";
		if (f->precision >= 0 && f->precision < 6)
			s = PF_SHORT_NULL;
	}
	len = 0;
	while ((f->precision < 0 || len < f->precision) && s[len])
	{
		if (len == INT_MAX - out->count)
		{
			out->count = -1;
			return ;
		}
		len++;
	}
	pf_text(out, f, s, len);
}
