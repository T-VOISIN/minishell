/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 17:25:28 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/07 12:01:27 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	g_rl_done;

static void	init_fd(t_data *data)
{
	data->pid = NULL;
	data->cmd = NULL;
	data->cyy = NULL;
	data->input = NULL;
	data->cmd_e = NULL;
	data->p_init = NULL;
	data->enw = NULL;
	data->back = 0;
	data->fd[F_OUT] = -2;
	data->fd[F_IN] = -2;
	data->fd[P_IN] = -2;
	data->fd[P_OUT] = -2;
	data->fd[SAVE] = -2;
	data->fd[SAVE_OUT] = -2;
	data->fd[CDUP] = 0;
	data->fd[ODUP] = 0;
}

static t_data	*init_data(t_data *data, char **env, int ac, char **av)
{
	char	*temp;

	(void) ac;
	(void) av;
	data = malloc (sizeof(t_data));
	if (!data)
		return (NULL);
	data->file = NULL;
	init_fd(data);
	if (env[0] == NULL || env[0][0] == 'V')
		data = make_env(data);
	else
	{
		data->home = getenv("HOME");
		data->env = init_env(env);
		if (!data->env)
			error (MALLOC_ERROR, data);
		temp = getenv("PWD");
		data->pwd = ft_strncpy(temp, ft_strlen(temp));
	}
	return (data);
}

int	main(int ac, char **av, char **env)
{
	t_data	*data;

	data = NULL;
	data = init_data(data, env, ac, av);
	if (!data)
		return (1);
	setup_signal_handlers();
	while (1)
	{
		data->input = readline("minishell>> ");
		if (!data->input)
			break ;
		if (data->input)
			add_history(data->input);
		data->enw = init_env_char(data->enw, &data->env, ft_lsts(data->env));
		if (ft_parse(data) == 0)
			pipex(data);
		if (data->p_init)
			free_parse(data, 0);
		free(data->input);
		data->enw = free_array(data->enw, size_env(data->enw));
	}
	free_end(data);
	printf("exit\n");
	return (0);
}
