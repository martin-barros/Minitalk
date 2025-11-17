/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 22:06:23 by mabarros          #+#    #+#             */
/*   Updated: 2025/11/16 19:33:06 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "talk.h"

int	g_checker = 0;

void	signal_handler(int num)
{
	(void)num;
	g_checker = 1;
}

static int	pid_valid(char *str)
{
	int i;
	int	x;

	x = 0;
	while (str[x])
	{
		if (!ft_isdigit(str[x]))
			return (0);
		x++;
	}
	i = ft_atoi(str);
	if (i <= 0)
		return (0);
	return (1);
}

static void	send_null(char c, int pid)
{
	int i;

	i = 8;
	while (0 < i)
	{
		g_checker = 0;
		if ((c & 1) == 1)
			kill(pid, SIGUSR1);
		else
			kill(pid, SIGUSR2);
		while(!g_checker)
			pause();
		c >>= 1;
		i--;
	}
}

static void	send_message(char *message, int pid)
{
	int		i;
	int		counter;
	char	c;

	i = 0;
	while (message[i])
	{
		c = message[i];
		counter = 8;
		while (counter > 0)
		{
			g_checker = 0;
			if ((c & 1) == 1)
				kill(pid, SIGUSR1);
			else
				kill(pid, SIGUSR2);
			while(!g_checker)
				pause();
			c >>= 1;
			counter--;
		}
		i++;
	}
}

int	main(int argc, char *argv[])
{
	int	pid;

	if (argc != 3)
		return (ft_printf("Invalid number of arguments!"), -1);
	if (!pid_valid(argv[1]))
		return (ft_printf("Invalid PID"), -1);
	pid = ft_atoi(argv[1]);
	signal(SIGUSR1, signal_handler);
	signal(SIGUSR2, signal_handler);
	send_message(argv[2], pid);
	send_null('\0', pid);
	return (0);
}
