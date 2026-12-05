NAME = libftprintf.a
LIBFT_PROJECT = project/libft

SRCS = project/ft_printf.c \
	project/utils/checks.c \
	project/utils/print.c \
	project/utils/initialize.c \
	project/types/type_s.c \
	project/types/type_id.c \
	project/types/type_u.c \
	project/types/type_x.c \
	project/types/type_p.c
OBJS = $(SRCS:.c=.o)

CC ?= cc
AR ?= ar
RM ?= rm -f
CFLAGS ?= -Wall -Wextra -Werror
CPPFLAGS += -I$(LIBFT_PROJECT)

all: $(NAME)

$(NAME): $(OBJS) libft
	$(AR) rcs $@ $(OBJS)

libft:
	$(MAKE) -C $(LIBFT_PROJECT) all
	cp $(LIBFT_PROJECT)/libft.a $(NAME)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)
	$(MAKE) -C $(LIBFT_PROJECT) clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIBFT_PROJECT) fclean

re: fclean all

test: $(NAME)
	$(MAKE) -C tester
	./tester/tester m

norminette:
	norminette project

.PHONY: all libft clean fclean re test norminette
