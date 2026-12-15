NAME = push_swap

CC = cc

CFLAGS = -Wall -Wextra -Werror

SRC =  main.c parsing_to_struct.c fill_inputs.c count_all_numbers.c ft_split.c parse_split.c free_split.c atoi_push_swap.c checkduplicatevalues.c struct_a.c operations_a.c operations_b.c operations_both.c disorder.c simple.c medium.c struct_size.c print_operations.c

OBJ = $(SRC:.c=.o)

.PHONY: all clean fclean re

all: $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
		rm -f $(NAME)

re: fclean all

%.o: %.c push_swap.h
		$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJ)
		$(CC) $(CFLAGS) $(OBJ) -o $(NAME)