NAME = codexion
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
INC = -Iinclude
SRC_DIR = src
OBJ_DIR = obj

SRCS = main.c \
       parsing.c \
	   errors.c \
	   time_utils.c \
	   log.c \
	   heap.c \
	   heap_utils.c \
	   dongle.c \
	   dongle_utils.c \
	   dongle_wait.c \
	   coder.c \
	   gate.c \
	   run.c

OBJS = $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

DEPS = $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p obj/
	$(CC) $(CFLAGS) $(INC) -MMD -MP -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re
