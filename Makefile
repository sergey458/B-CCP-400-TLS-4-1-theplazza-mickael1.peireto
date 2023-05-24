##
## EPITECH PROJECT, 2023
## B-CCP-400-TLS-4-1-panoramix-florian.azema
## File description:
## Makefile
##

SRC = 	plazza.cpp	\
		commander.cpp	\
		receiver.cpp	\
		fakekitchen.cpp	\
		communicator.cpp	\
		Pizza.cpp 		\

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
