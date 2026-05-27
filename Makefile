SRC_C = ../Color/Color.cpp main.cpp PmergeMe.cpp
OBJ_C = $(SRC_C:.cpp=.o)
NAME_C = PmergeMe
CC = c++
CFLAGS = -Wall -Wextra -Werror -std=c++98

all: $(NAME_C)

$(NAME_C): $(OBJ_C)
	@$(CC) $(CFLAGS) -o $@ $^

%.o: %.cpp
	@$(CC) $(CFLAGS) -c $< -o $@

haha: all
	@valgrind --leak-check=full --show-leak-kinds=all --track-fds=yes --track-origins=yes --log-file="leaks.log" ./$(NAME_C) "1 2 3 4 5 + + + *"

clean:
	@rm -f $(OBJ_C)

fclean: clean
	@rm -f $(NAME_C)
	@rm -f leaks.log

re: fclean all

.PHONY: all clean fclean re