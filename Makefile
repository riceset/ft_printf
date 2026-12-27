# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: tkomeno <tkomeno@student.42tokyo.jp>       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2022/04/30 02:45:29 by tkomeno           #+#    #+#              #
#    Updated: 2022/09/17 16:34:22 by tkomeno          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libftprintf.a

FILES = ft_printf.c \
		utils.c

SRCS = $(addprefix sources/,$(FILES))

OBJS = $(SRCS:.c=.o)

INCLUDES = -I includes

CFLAGS = -Wall -Wextra -Werror $(INCLUDES)

AR = ar -rc

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) $(NAME) $(OBJS)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME) tests/test_printf tests/demo

re: fclean
	$(MAKE) all

test: $(NAME)
	$(CC) $(CFLAGS) tests/test_printf.c $(NAME) -o tests/test_printf
	./tests/test_printf

demo: $(NAME)
	$(CC) $(CFLAGS) tests/demo.c $(NAME) -o tests/demo
	./tests/demo

.PHONY: all clean fclean re test demo
