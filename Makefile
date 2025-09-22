NAME = minishell

CC = cc

CFLAGS = -Wall -Wextra -Werror -g3

SRCS =	builtin/main.c\
		builtin/new_split.c\
		builtin/pwd.c\
		builtin/export.c\
		builtin/echo.c\
		builtin/echo_parse.c\
		builtin/parse_export.c\
		builtin/exit.c\
		builtin/env.c\
		builtin/init_env.c\
		builtin/export_tool.c\
		builtin/export_tool_2.c\
		builtin/cd.c\
		builtin/utils.c\
		builtin/signal.c\
		builtin/unset.c\
		builtin/builtin_tool.c\
		builtin/builtin_tool2.c\
		builtin/tool_signal.c\
		parsing/parse.c\
		parsing/parse_expand.c\
		parsing/pa_tool2.c\
		parsing/pa_tool.c\
		parsing/pa_tab.c\
		parsing/pa_heredoc.c\
		parsing/pa_copy.c\
		parsing/pa_open.c\
		parsing/pa_extra.c\
		parsing/pa_extra2.c\
		parsing/ft_gnl_utils.c\
		parsing/gnl.c\
		pipex/pipex_fd.c\
		pipex/pipex_clean.c\
		pipex/pipex_parent.c\
		pipex/pipex_utils.c\
		pipex/pipex.c\
		pipex/ft_exec.c\
		pipex/give_pwd.c\
		pipex/builtin.c\
		pipex/ft_split.c\

OBJS = ${SRCS:.c=.o}

LIBFT_DIR = libft
LIBFT_A = libft/libft.a

LBFT_SRC = ft_atoi.c ft_bzero.c ft_calloc.c ft_isalnum.c\
			ft_isalpha.c ft_isascii.c ft_isdigit.c\
			ft_isprint.c ft_itoa.c ft_memchr.c ft_memcmp.c\
			ft_memcpy.c ft_memmove.c ft_memset.c\
			ft_putchar_fd.c ft_putendl_fd.c ft_putnbr_fd.c ft_putstr_fd.c\
			ft_split.c ft_strchr.c ft_strjoin.c ft_strlcat.c ft_strlcpy.c\
			ft_strlen.c  ft_strmapi.c ft_strncmp.c ft_strnstr.c\
			ft_strrchr.c ft_strdup.c ft_striteri.c ft_strtrim.c\
			ft_substr.c ft_tolower.c ft_toupper.c ft_printf.c

LBFT_F = $(addprefix $(LIBFT_DIR)/, $(LBFT_SRC))

all : $(NAME)

$(LIBFT_A): libft/libft.h $(LBFT_F)
			$(MAKE) -C $(LIBFT_DIR) -s

$(NAME): $(LIBFT_A) $(OBJS)
			${CC} ${CFLAGS} -I include -I libft/ -o $@ $^ -Llibft -lft -lreadline

%.o: %.c include/minishell.h libft/libft.h
			${CC} ${CFLAGS} -Iinclude -Ilibft/ -c $< -o $@

force:
		make -C libft
		
clean:
		@$(MAKE) -C $(LIBFT_DIR) clean -s
		@$(RM) $(OBJS)

fclean: clean
		@$(MAKE) -C $(LIBFT_DIR) fclean -s
		@$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re force
