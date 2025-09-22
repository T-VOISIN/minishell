/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 12:53:42 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/07 12:02:35 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define _POSIX_C_SOURCE 200809L

# include <readline/readline.h>
# include <readline/history.h>
# include "../libft/libft.h"
# include <stdlib.h>
# include <string.h>
# include <stdio.h>
# include <signal.h>
# include <limits.h>
# include <sys/types.h>
# include <dirent.h>
# include <stdbool.h>
# include <sys/stat.h>
# include <unistd.h>
# include <sys/wait.h>
# include <errno.h>
# include <fcntl.h>

extern int	g_rl_done;

typedef enum e_codes
{
	GOOD,
	PIPE,
	D_PIPE,
	ADD,
	D_ADD,
	INFILE,
	HEREDOC,
	NEW_FILE,
	ADD_FILE,
	CMD,
	EMPTY,
	QUOTE,
	DOUBLE_QUOTE,
	PIPE_ERROR,
	PID_ERROR,
	MALLOC_ERROR,
	OPEN_ERROR,
	DUP_ERROR,
	CMD_ERROR,
	EXEC_ERROR,
	CLOSE_ERROR,
	ACCESS_F_ERROR,
	ACCESS_R_ERROR,
	ACCESS_W_ERROR
}	t_codes;

enum	e_fd
{
	P_IN,
	P_OUT,
	F_IN,
	F_OUT,
	SAVE,
	SAVE_OUT,
	ODUP,
	CDUP
};

typedef struct s_parse
{
	char			*str;
	int				flag;
	struct s_parse	*next;
	struct s_parse	*prev;
}	t_parse;

typedef struct env_s
{
	char			*name;
	char			*val;
	int				flag;
	struct env_s	*next;
}	t_env;

typedef struct data_s
{
	char	*input;
	char	*home;
	char	*pwd;
	char	*path_cmd;
	char	*cmd;
	char	**cmd_e;
	char	**file;
	int		fd[8];
	int		nb_cmd;
	int		nb_exec;
	int		i;
	pid_t	last_pid;
	pid_t	*pid;
	t_parse	*p;
	t_parse	*p_init;
	t_parse	*cyy;
	int		back;
	char	**enw;
	t_env	*env;
}	t_data;

/* PIPEX */

int		ft_free_split(char ***s, int back);
char	**pip_split(int *size, char *s, char *cmd, char c);
int		ft_close(int *fd, t_data *data);
int		ft_putstr_fdx(char *s, int fd, char *s2, int x);
t_parse	*error(int x, t_data *data);
void	init_pipex(t_data *data);
int		pipex(t_data *t);
int		fd_close_all(t_data *data);
void	parent_process(t_data *d);
void	wait_final(t_data *d);
void	bad_end_execute(t_data *d, int back);
void	clean_fork(t_data *data);
int		no_command(char ***path, char *cmd, t_data *d);
int		setup_child_stdout(t_data *d);
int		ft_execute(char **enw, t_data *data);
int		star_close(int fd, t_data *d);
int		dup_close(int fd_src, int fd_dst, t_data *t, int opt);
int		process_next(t_data *t);

/* FIND_PWD */

void	ft_free(char **dest);
char	**find_start(char **env);
char	*ft_srchr(char *str, char c);

/* PARSING */

size_t	p_strlen(const char *s);
int		cpy_parse(t_data *d);
void	def_flag_parse(t_parse *p);
void	ft_here_doc(char *limiter, t_data *d, int flag, int size);
void	p_del_node(t_data *d, int x);
char	**free_array(char **array, int i);
char	*p_strdup(const char *s);
char	*p_strjoin(char *s1, char *s2);
char	*free_strdup(char *s, int x);
char	*put_expand(char *s, t_data *d, int x);
char	*char_expand(char *name, char **env);
int		ft_tab_free(char **ta, int x);
int		free_parse(t_data *d, int back);
int		p_size(t_parse *p);
int		open_all_fd(t_data *d);
int		ft_parse(t_data *d);
int		parse_tab(t_data *d);
int		join_all(t_data *d);
int		select_parse(t_data *d, int y);
int		parse_close(t_data *d, int x);
int		bad_open(int fd, t_data *d);
int		p_isalnum(char c);
int		extra_parse(t_data *d);
int		little_join(t_parse *p);
int		check_flag(t_data *d);
int		parse_split_space(t_data *d, int *j);
void	destroy_dollar(char *s);
int		parse_split(t_data *d);
void	handle_heredoc(t_data *d);
char	**del_ec_ex(char **s, char *ex);

/* BUILT */

int		check_built_in(char **s, t_data *t);
int		is_buitin(char *s);
int		select_fd(t_data *d);

/*  CD  */

int		maj_oldpwd(t_data *t);
int		ft_cd(char **s, t_data *t);
size_t	nb_backslash(char *str);
int		return_error_cd(char *s, t_data *t, int ind);

/*  PWD  */

int		ft_pwd(t_data *t, char **s);
int		create_env_node(t_data *t);
int		change_oldpwd(t_data *t);

/* UNSET */

int		ft_unset(char **s, t_data *t);

/*  EXPORT  */

int		ft_export(char **s, t_data *t);
int		ft_env(char **s, t_env **t, t_data *d);
int		print_env_exp(t_data *t, int fd);
int		change_content(char *start, char *end, t_env **t);
int		add_arg_env(char *all, char *end, t_env **t);
char	*bye_c(char *s, char c);
int		add_export(t_data *t, char *s, int i);
t_env	*ft_last(t_env **lst);
char	**parse_export(t_parse *p, t_data *d);

/* ECHO */

int		ft_echo(t_data *d);
char	**parse_echo(t_parse *p, t_data *d);

/* EXIT */

int		ft_exit(char **s, t_data *t);

/*  INIT_ENV */

char	*ft_putnbr_base(unsigned int nbr, char *base, char *str, int i);
char	*ft_print_base(int y, char *base);
char	*change_shlvl(char *s);
t_env	*init_env(char **env);
t_data	*make_env(t_data *t);

/* SIGNAL */

void	setup_signal_handlers(void);
void	sig_ef(int sig);
void	sig_qchilf(int sig);
void	ctrc_signal(int sig);
void	safe_sigaction(int sig, struct sigaction *sa);

/*  UTILS  */

int		size_env(char **env);
int		check_valid_name(char *s);
char	*ft_strncpy(const char *src, size_t size);
t_env	*get_envi(char *str, t_env **t);
int		get_env(char *str, t_env **t);
t_env	*new_env(char *start, char *end, int x);
int		return_flag(char *str, char *start);
char	**init_env_char(char **env, t_env **t, int size);
int		ft_lsts(t_env *lst);
void	free_end(t_data *t);
char	**ft_new_split(char *s, char c);
int		star_close(int fd, t_data *d);
char	*ft_strjoinn(const char *s1, char *s2);
char	*ft_strjoin_fs1(char *s1, char *s2, int ind, t_data *t);
void	*ft_freesplit(char **dest, size_t len);
void	free_cyy(t_data *d);
char	*force_join(char const *s1, char const *s2);
int		def_nb_cmd(t_data *data);
void	unlink_file(t_data *data);
void	init_heredoc(t_data *data);

#endif
