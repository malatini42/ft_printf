LIBFTPRINTF_DIR ?= ../
ERROR_LIMIT ?= 0

NAME = tester
LIBTEST = libtest/libtest.a
LIBFTPRINTF = $(LIBFTPRINTF_DIR)/libftprintf.a
SRC_DIR = src
OBJ_DIR = obj
SRCS = main.c tests.c get_next_line.c get_next_line_utils.c utils.c
OBJS = $(addprefix $(OBJ_DIR)/,$(SRCS:.c=.o))
HEADERS = $(wildcard $(SRC_DIR)/*.h) libtest/libtest.h

CC ?= cc
CFLAGS ?= -Wall -Wextra -Werror
CPPFLAGS += -DERROR_LIMIT=$(ERROR_LIMIT) -DBUFFER_SIZE=32
RM ?= rm -f
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Linux)
LDLIBS += -ldl
endif

all: $(NAME)

$(NAME): $(LIBFTPRINTF) $(LIBTEST) $(HEADERS) $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -L./libtest -L$(LIBFTPRINTF_DIR) \
		-o $@ -ltest -lftprintf $(LDLIBS)

$(LIBFTPRINTF):
	$(MAKE) -C $(LIBFTPRINTF_DIR)

$(LIBTEST):
	$(MAKE) -C libtest CFLAGS="$(CFLAGS)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS) Makefile
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: $(NAME)
	./$(NAME)

clean:
	$(MAKE) -C libtest clean
	$(MAKE) -C $(LIBFTPRINTF_DIR) clean
	$(RM) $(OBJS)

fclean: clean
	$(MAKE) -C libtest fclean
	$(MAKE) -C $(LIBFTPRINTF_DIR) fclean
	$(RM) $(NAME)

re: fclean all

.PHONY: all run clean fclean re
