NAME = libftprintf.a
LIBFT_PROJECT = project/libft

SRCS = project/ft_printf.c \
	project/utils/checks.c \
	project/utils/print.c \
	project/types/type_s.c \
	project/types/type_id.c \
	project/types/type_u.c \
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

%.o: %.c project/includes/ft_printf.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS) tests/print.test.o
	$(MAKE) -C $(LIBFT_PROJECT) clean

fclean: clean
	$(RM) $(NAME) tests/format_tests tests/write_tests
	$(MAKE) -C $(LIBFT_PROJECT) fclean

re: fclean all

tests/format_tests: tests/format_tests.c $(NAME)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(NAME) $(LDFLAGS) -o $@

bonus: $(NAME)

tests/print.test.o: project/utils/print.c project/includes/ft_printf.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -Dwrite=test_write -c $< -o $@

tests/write_tests: tests/write_tests.c tests/print.test.o $(NAME)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< tests/print.test.o $(NAME) $(LDFLAGS) -o $@

test-unit: tests/format_tests tests/write_tests
	./tests/format_tests
	./tests/write_tests

test: test-unit
	$(MAKE) -C tester
	cd tester && ./tester

norminette:
	norminette project

.PHONY: all test-unit bonus libft clean fclean re test norminette

.PHONY: coverage
coverage:
	sh tests/coverage.sh
