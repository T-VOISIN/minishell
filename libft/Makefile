NAME = libft.a

RM = rm -rf
CC = cc
AR = ar -rsc
CFLAGS = -Wall -Wextra -Werror -g3
OBJS= $(SRCS:.c=.o)
OBJS_B= $(SRCS_B:.c=.o)
OBJS_ALL= $(OBJS) $(OBJS_B)

HEADER = libft.h

SRCS =ft_atoi.c ft_bzero.c ft_calloc.c ft_isalnum.c\
			ft_isalpha.c ft_isascii.c ft_isdigit.c\
			ft_isprint.c ft_itoa.c ft_memchr.c ft_memcmp.c\
			ft_memcpy.c ft_memmove.c ft_memset.c\
			ft_putchar_fd.c ft_putendl_fd.c ft_putnbr_fd.c ft_putstr_fd.c\
			ft_split.c ft_strchr.c ft_strjoin.c ft_strlcat.c ft_strlcpy.c\
			ft_strlen.c  ft_strmapi.c ft_strncmp.c ft_strnstr.c\
			ft_strrchr.c ft_strdup.c ft_striteri.c ft_strtrim.c\
			ft_substr.c ft_tolower.c ft_toupper.c ft_printf.c

SRCS_B =ft_lstadd_front_bonus.c ft_lstadd_back_bonus.c\
			ft_lstdelone_bonus.c ft_lstclear_bonus.c\
			ft_lstlast_bonus.c ft_lstiter_bonus.c\
			ft_lstnew_bonus.c ft_lstmap_bonus.c\
			ft_lstsize_bonus.c

all: $(NAME)

$(NAME): $(HEADER) $(OBJS) 
	$(AR) $(NAME) $(OBJS)

bonus : .bonus

.bonus: $(OBJS_ALL)
		$(AR) $(NAME) $(OBJS_ALL)
		touch .bonus

%.o : %.c $(HEADER)
		$(CC) $(CFLAGS) -o $@ -c $<

clean:
	$(RM) *.o

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re bonus
