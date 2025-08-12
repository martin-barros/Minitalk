/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabarros <mabarros@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 22:06:23 by mabarros          #+#    #+#             */
/*   Updated: 2025/08/12 17:04:40 by mabarros         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "talk.h"

void	signalHandler(int sig)
{
	printf("Caught signal %d\n", sig);
	exit(0);
}

int	main(int argc, char *argv[])
{
	int			pid;
	static char	**bit_list;
	
	signal(SIGINT, signalHandler);
	if (argc != 3)
		return (write(2, "Invalid number of arguments!\nTry again!\n", 40), -1);
	if (!pid_valid(argv[1]))
		return (write(2, "Invalid PID number!\nTry again!\n", 31), -1);
	pid = ft_atoi(argv[1]);
	message_2_bit(argv[2], &bit_list);
	send_message(bit_list, pid);
	return (0);
}
