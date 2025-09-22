/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 17:19:14 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/05 09:44:34 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ctrc_signal(int sig)
{
	(void)sig;
	printf("\n");
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
	g_rl_done = 1300;
}

void	sig_qchilf(int sig)
{
	(void)sig;
	ft_putstr_fd("Quit (core Dump)\n", 2);
	g_rl_done = 131;
}

void	sig_ef(int sig)
{
	(void)sig;
	ft_putstr_fd("\n", 2);
	g_rl_done = 130;
}

void	here_sign(struct sigaction sa)
{
	sa.sa_handler = sig_ef;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	safe_sigaction(SIGINT, &sa);
}

void	setup_signal_handlers(void)
{
	struct sigaction	sa;

	if (g_rl_done == 0)
	{
		sa.sa_handler = ctrc_signal;
		sigemptyset(&sa.sa_mask);
		sa.sa_flags = SA_RESTART;
		safe_sigaction(SIGINT, &sa);
		sa.sa_handler = SIG_IGN;
		safe_sigaction(SIGQUIT, &sa);
	}
	if (g_rl_done == 1)
	{
		sa.sa_handler = sig_ef;
		sigemptyset(&sa.sa_mask);
		sa.sa_flags = SA_RESTART;
		safe_sigaction(SIGINT, &sa);
		sa.sa_handler = sig_qchilf;
		safe_sigaction(SIGQUIT, &sa);
	}
	if (g_rl_done == 2)
		here_sign(sa);
}
