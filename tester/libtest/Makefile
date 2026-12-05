NAME = libtest.a
SRCS = string.c print_errors.c diff.c
OBJS = $(SRCS:.c=.o)

CC ?= cc
AR ?= ar
RM ?= rm -f
CFLAGS ?= -Wall -Wextra -Werror

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) rcs $@ $(OBJS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
