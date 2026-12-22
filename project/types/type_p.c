/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   type_p.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/03/18 10:47:41 by malatini          #+#    #+#             */
/*   Updated: 2023/10/02 17:49:03 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"

void	pf_pointer(t_output *out, t_format *f, void *ptr)
{
	if (!ptr)
	{
		pf_text(out, f, PF_NULL_POINTER, sizeof(PF_NULL_POINTER) - 1);
		return ;
	}
	f->sign = 0;
	pf_number(out, f, (uintptr_t)ptr);
}
