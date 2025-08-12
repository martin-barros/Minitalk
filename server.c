/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabarros <mabarros@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 22:06:17 by mabarros          #+#    #+#             */
/*   Updated: 2025/08/12 21:39:35 by mabarros         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "talk.h"

static t_info	info;

void	signal_handler(int signum)
{
	static int	c;
	static char	d;
	static int	count;

	count = 31;	
	if (info.count < 32)
	{	
		if (signum == SIGUSR1)
			c |= (1 << (count));
		count--;
		if (info.count >= 32)
			malloc_it(c, &info);
		info.count++;
	}
	else
	{
		if (signum == SIGUSR1)
			c |= (1 << (info.letter_count));
		info.letter_count--;
		if (info.letter_count == 0)
			add_letter(d, &info);
	}
}

int	main(void)
{
	info.count = 0;
	info.letter_pos = 0;
	info.letter_count = 7;
	signal(SIGUSR1, signal_handler);
	signal(SIGUSR2, signal_handler);
	ft_printf("PID: %d\n", getpid());
	ft_printf("listening...\n");
	while (1)
		pause();
	return (0);
}
