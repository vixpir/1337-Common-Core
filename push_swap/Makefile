NAME= push_swap
BONUS_NAME= checker
CFLAGS= -Wall -Wextra -Werror

LIBFT_DIR= libft
LIBFT= $(LIBFT_DIR)/libft.a

SRCS= src/push_swap.c \
		src/parse/parse_flag.c src/parse/parse_args.c src/parse/parse_int.c \
		src/stack/append_node.c src/stack/assign_indices.c src/stack/is_sorted.c \
		src/stack/free_stack.c src/stack/has_duplicate.c \
		src/ops/op_push.c src/ops/op_swap.c src/ops/op_rotate.c src/ops/op_rev_rotate.c \
		src/utils/disorder.c src/utils/bench.c \
		src/algo/sort_simple.c src/algo/sort_medium.c src/algo/sort_complex.c

BONUS_SRCS	= bonus/checker_bonus.c bonus/exec_op_bonus.c \
				bonus/gnl_bonus.c bonus/gnl_utils_bonus.c \
				src/stack/append_node.c src/stack/is_sorted.c src/stack/free_stack.c src/stack/has_duplicate.c \
				src/parse/parse_int.c src/ops/op_push.c src/ops/op_swap.c src/ops/op_rotate.c src/ops/op_rev_rotate.c

OBJS= $(SRCS:.c=.o)
BONUS_OBJS= $(BONUS_SRCS:.c=.o)

all: $(NAME)

bonus: $(BONUS_NAME)

$(NAME): $(OBJS) $(LIBFT)
	cc $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(BONUS_NAME): $(BONUS_OBJS) $(LIBFT)
	cc $(CFLAGS) $(BONUS_OBJS) $(LIBFT) -o $(BONUS_NAME)

%.o: %.c include/push_swap.h
	cc $(CFLAGS) -c $< -o $@

bonus/%.o: bonus/%.c include/checker_bonus.h include/push_swap.h
	cc $(CFLAGS) -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

clean:
	rm -f $(OBJS) $(BONUS_OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re bonus