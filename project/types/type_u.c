/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   type_u.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/03/16 15:23:14 by malatini          #+#    #+#             */
/*   Updated: 2023/10/02 17:49:14 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"

static int	prefix_size(t_format *f, uintmax_t value)
{
	if (f->type == 'p')
		return (2);
	if (f->alternate && value && (f->type == 'x' || f->type == 'X'))
		return (2);
	return (f->sign != 0);
}

static int	digits(char *end, t_format *f, uintmax_t value)
{
	const char	*alphabet;
	int			base;
	int			len;

	alphabet = "0123456789abcdef";
	if (f->type == 'X')
		alphabet = "0123456789ABCDEF";
	base = 10;
	if (f->type == 'p' || f->type == 'x' || f->type == 'X')
		base = 16;
	len = 0;
	if (!value && f->precision != 0)
		*--end = '0';
	if (!value)
		return (f->precision != 0);
	while (value)
	{
		*--end = alphabet[value % base];
		value /= base;
		len++;
	}
	return (len);
}

static void	prefix(t_output *out, t_format *f, int size)
{
	if (size == 1)
		pf_write(out, &f->sign, 1);
	else if (size == 2 && f->type == 'X')
		pf_write(out, "0X", 2);
	else if (size == 2)
		pf_write(out, "0x", 2);
}

static int	zero_count(t_format *f, int mark, int len)
{
	if (f->precision > len)
		return (f->precision - len);
	if (f->zero && !f->left && f->precision < 0 && f->width > mark + len)
		return (f->width - mark - len);
	return (0);
}

void	pf_number(t_output *out, t_format *f, uintmax_t value)
{
	char	buffer[sizeof(uintmax_t) * CHAR_BIT];
	int		len;
	int		mark;
	int		zeros;
	int		spaces;

	len = digits(buffer + sizeof(buffer), f, value);
	mark = prefix_size(f, value);
	zeros = zero_count(f, mark, len);
	if (zeros > INT_MAX - out->count - mark - len
		|| f->width > INT_MAX - out->count)
	{
		out->count = -1;
		return ;
	}
	spaces = f->width - mark - len - zeros;
	if (!f->left)
		pf_pad(out, ' ', spaces);
	prefix(out, f, mark);
	pf_pad(out, '0', zeros);
	pf_write(out, buffer + sizeof(buffer) - len, len);
	if (f->left)
		pf_pad(out, ' ', spaces);
}
