##
## EPITECH PROJECT, 2023
## B-CCP-400-TLS-4-1-panoramix-florian.azema
## File description:
## Makefile
##

SRC = 	src/plazza.cpp	\
		src/commander.cpp	\
		src/receiver.cpp	\
		src/kitchen.cpp	\
		src/communicator.cpp	\
		src/pizza.cpp 		\
		src/encapsulation.cpp	\
		src/cook.cpp	\

FLAGS = -lrt -pthread
		

OBJ = $(SRC:.cpp=.o)

EXEC = plazza

all: $(EXEC)

$(EXEC): $(OBJ)
	g++ $(FLAGS) $^ -o $(EXEC) -pthread

%.o: %.cpp
	g++ $(FLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(EXEC)

re: fclean all

.PHONY: all clean fclean re
