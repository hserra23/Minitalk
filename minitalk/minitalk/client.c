/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hserra <hserra@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 12:28:09 by hserra            #+#    #+#             */
/*   Updated: 2025/09/24 15:49:25 by hserra           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	ack_handler(int sig)
{
	(void)sig;
}

void	send_char(pid_t server_pid, char c)
{
	int	i;

	i = 0;
	while (i < 8)
	{
		if ((c >> i) & 1)
			kill(server_pid, SIGUSR2);
		else
			kill(server_pid, SIGUSR1);
		usleep(50000);
		i++;
	}
}

int	main(int argc, char **argv)
{
	pid_t	server_pid;
	char	*message;
	int		i;

	i = -1;
	if (argc != 3)
	{
		write(2, "Usage: ./client [PID] [message]\n", 32);
		return (1);
	}
	server_pid = (pid_t)ft_atoi(argv[1]);
	if (server_pid <= 0)
	{
		write(2, "Error: Invalid PID. PID must be positive.\n", 42);
		return (1);
	}
	message = argv[2];
	if (message[0] == '\0')
	{
		write(2, "Error: Message cannot be empty.\n", 32);
		return (1);
	}
	signal(SIGUSR1, ack_handler);
	while (message[++i])
		send_char(server_pid, message[i]);
}
