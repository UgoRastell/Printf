/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: urastell <urastell@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:40:51 by urastell          #+#    #+#             */
/*   Updated: 2026/12/02 17:19:54 by urastell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	main(void)
{
	int	x;
	int	r1;
	int	r2;

	x = 0;
	r1 = printf("%i%d%pa%cb%%c\n", 1, -2, &x, 'X');
	fflush(stdout);
	r2 = ft_printf("%i%d%pa%cb%%c\n", 1, -2, &x, 'X');
	printf("printf=%d ft_printf=%d\n", r1, r2);
	return (0);
}
