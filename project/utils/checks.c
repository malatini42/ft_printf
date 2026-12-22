/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checks.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/03/09 18:38:25 by malatini          #+#    #+#             */
/*   Updated: 2023/10/07 17:17:28 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"

static int	read_flags(char c, t_format *f)
{
	if (c == '-')
		f->left = 1;
	else if (c == '0')
		f->zero = 1;
	else if (c == '#')
		f->alternate = 1;
	else if (c == '+' || c == ' ')
	{
		if (f->sign != '+')
			f->sign = c;
	}
	else
		return (0);
	return (1);
}

static int	read_size(const char **s, va_list *args, int *size)
{
	int	digit;

	if (**s == '*')
	{
		(*s)++;
		*size = va_arg(*args, int);
		return (1);
	}
	*size = 0;
	while (**s >= '0' && **s <= '9')
	{
		digit = **s - '0';
		if (*size > (INT_MAX - digit) / 10)
			return (0);
		*size = *size * 10 + digit;
		(*s)++;
	}
	return (1);
}

static int	valid_type(char c)
{
	return (c == 'c' || c == 's' || c == 'p' || c == 'd' || c == 'i'
		|| c == 'u' || c == 'x' || c == 'X' || c == '%');
}

int	pf_parse(const char **s, t_format *f, va_list *args)
{
	*f = (t_format){0};
	f->precision = -1;
	while (read_flags(**s, f))
		(*s)++;
	if (!read_size(s, args, &f->width) || f->width == INT_MIN)
		return (0);
	if (f->width < 0)
	{
		f->left = 1;
		f->width = -f->width;
	}
	if (**s == '.')
	{
		(*s)++;
		if (!read_size(s, args, &f->precision))
			return (0);
	}
	if (!valid_type(**s))
		return (0);
	f->type = **s;
	(*s)++;
	return (1);
}
