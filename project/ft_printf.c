/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/03/09 15:49:36 by malatini          #+#    #+#             */
/*   Updated: 2023/10/07 18:38:56 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/ft_printf.h"

static void	convert(t_output *out, t_format *f, va_list *args)
{
	char	c;

	if (f->type == 'c')
	{
		c = va_arg(*args, int);
		pf_text(out, f, &c, 1);
	}
	else if (f->type == 's')
		pf_string(out, f, va_arg(*args, char *));
	else if (f->type == 'p')
		pf_pointer(out, f, va_arg(*args, void *));
	else if (f->type == 'd' || f->type == 'i')
		pf_signed(out, f, va_arg(*args, int));
	else if (f->type == '%')
		pf_write(out, "%", 1);
	else
	{
		f->sign = 0;
		pf_number(out, f, va_arg(*args, unsigned int));
	}
}

static int	render(const char *s, va_list *args)
{
	t_output	out;
	t_format	f;
	const char	*start;

	out.count = 0;
	while (*s && out.count >= 0)
	{
		start = s;
		while (*s && *s != '%')
			s++;
		pf_write(&out, start, s - start);
		if (*s && out.count >= 0)
		{
			s++;
			if (!pf_parse(&s, &f, args))
				return (-1);
			convert(&out, &f, args);
		}
	}
	return (out.count);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		result;

	if (!format)
		return (-1);
	va_start(args, format);
	result = render(format, &args);
	va_end(args);
	return (result);
}
