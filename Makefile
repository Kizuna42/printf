# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/01/29 15:10:10 by kizuna            #+#    #+#              #
#    Updated: 2025/03/06 18:16:57 by kizuna           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libftprintf.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -Iinclude
SOURCES = srcs/ft_printf.c srcs/ft_printf_flag.c srcs/ft_printf_utils.c \
          srcs/ft_print_s.c srcs/ft_print_int.c
OBJECTS = $(patsubst srcs/%.c,obj/%.o,$(SOURCES))
LIB = libft/libft.a
LIB_SRC = $(wildcard libft/src/*/*.c)
TEST_BIN = test_printf
ALLOC_BIN = test_alloc
ALLOC_OBJ = obj/alloc_ft_split.o obj/alloc_ft_substr.o

all: $(NAME)

bonus: $(NAME)

$(NAME): $(OBJECTS) $(LIB) Makefile
	cp $(LIB) $@
	$(AR) rcs $@ $(OBJECTS)

$(LIB): $(LIB_SRC) libft/Makefile include/libft.h
	$(MAKE) -C libft CC="$(CC)" bonus

obj/%.o: srcs/%.c include/ft_printf.h include/libft.h Makefile
	@mkdir -p obj
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(TEST_BIN): $(NAME) $(wildcard tests/*.c) tests/test_printf.h
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/*.c $(NAME) -o $@

obj/alloc_%.o: libft/src/ft_str/%.c include/libft.h Makefile
	@mkdir -p obj
	$(CC) $(CPPFLAGS) $(CFLAGS) -Dmalloc=test_malloc -Dfree=test_free -c $< -o $@

$(ALLOC_BIN): $(wildcard tests/alloc/*) $(ALLOC_OBJ) $(NAME)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/alloc/*.c $(ALLOC_OBJ) $(NAME) -o $@

test: $(TEST_BIN) $(ALLOC_BIN)
	./$(TEST_BIN)
	./$(ALLOC_BIN)

norm:
	norminette srcs include libft tests

clean:
	$(RM) -r obj
	$(MAKE) -C libft clean

fclean: clean
	$(RM) $(NAME) $(LIB) $(TEST_BIN) $(ALLOC_BIN) test_sanitize

re: fclean
	$(MAKE) all

.PHONY: all clean fclean re bonus test norm
