/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/03/03 21:34:08 by malatini          #+#    #+#             */
/*   Updated: 2023/10/07 18:35:50 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <limits.h>
# include <stdarg.h>
# include <stdint.h>
# include <unistd.h>

# ifdef __APPLE__
#  define PF_NULL_POINTER "0x0"
#  define PF_SHORT_NULL "(null)"
# else
#  define PF_NULL_POINTER "(nil)"
#  define PF_SHORT_NULL ""
# endif

typedef struct s_format
{
	int		width;
	int		precision;
	int		left;
	int		zero;
	int		alternate;
	char	sign;
	char	type;
}	t_format;

typedef struct s_output
{
	int	count;
}	t_output;

int		ft_printf(const char *format, ...);
int		pf_parse(const char **s, t_format *f, va_list *args);
void	pf_write(t_output *out, const char *s, size_t n);
void	pf_pad(t_output *out, char c, int n);
void	pf_text(t_output *out, t_format *f, const char *s, int len);
void	pf_string(t_output *out, t_format *f, const char *s);
void	pf_number(t_output *out, t_format *f, uintmax_t value);
void	pf_signed(t_output *out, t_format *f, int n);
void	pf_pointer(t_output *out, t_format *f, void *ptr);

#endif
