NAME = get_next_line.a
BONUS_NAME = get_next_line_bonus.a
CC = cc
FLAGS = -Wall -Wextra -Werror

SRC	= get_next_line.c get_next_line_utils.c
BONUS_SRC = get_next_line_bonus.c get_next_line_utils_bonus.c

OBJS = $(SRC:.c=.o)
BONUS_OBJS = $(BONUS_SRC:.c=.o)

all: $(NAME)
bonus: $(BONUS_NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)
$(BONUS_NAME): $(BONUS_OBJS)
	ar rcs $(BONUS_NAME) $(BONUS_OBJS)

%.o: %.c
	$(CC) $(FLAGS) -c $< -o $@

$(OBJS): get_next_line.h
$(BONUS_OBJS): get_next_line_bonus.h

clean:
	rm -f $(OBJS) $(BONUS_OBJS)
fclean: clean
	rm -f $(NAME) $(BONUS_NAME)
re: fclean all

.PHONY: all bonus clean fclean re
	
