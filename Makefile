NAME		= philo

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
RM			= rm -f
LDFLAGS		= -pthread

INC_DIR		= include
SRC_DIR		= src
ROUTINE_DIR	= $(SRC_DIR)/routine
threading_DIR	= $(SRC_DIR)/threading

INCLUDES	= -I$(INC_DIR)

SRC			= $(SRC_DIR)/main.c \
			  $(SRC_DIR)/init/init.c \
			  $(ROUTINE_DIR)/philo.c \
			  $(ROUTINE_DIR)/philo_eat.c \
			  $(ROUTINE_DIR)/action.c \
			  $(threading_DIR)/forks.c \
			  $(threading_DIR)/thread.c \
			  $(threading_DIR)/monitor.c \
			  $(SRC_DIR)/utils/utils.c

OBJ			= $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LDFLAGS) -o $(NAME)

%.o: %.c $(INC_DIR)/philo.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re