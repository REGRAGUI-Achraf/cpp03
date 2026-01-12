# Compiler and flags
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

# Target executable
NAME = fragtrap

# Source files
SRCS = main.cpp \
       ClapTrap.cpp \
       FragTrap.cpp

# Object files
OBJS = $(SRCS:.cpp=.o)

# Header files
HEADERS = ClapTrap.hpp \
          FragTrap.hpp

# Colors for output
GREEN = \033[0;32m
RED = \033[0;31m
BLUE = \033[0;34m
NC = \033[0m # No Color

# Rules
all: $(NAME)

$(NAME): $(OBJS)
	@$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)
	@echo "$(GREEN)✓ $(NAME) compiled successfully!$(NC)"

%.o: %.cpp $(HEADERS)
	@$(CXX) $(CXXFLAGS) -c $< -o $@
	@echo "$(BLUE)✓ Compiled: $<$(NC)"

clean:
	@rm -f $(OBJS)
	@echo "$(RED)✗ Object files removed$(NC)"

fclean: clean
	@rm -f $(NAME)
	@echo "$(RED)✗ Executable removed$(NC)"

re: fclean all

.PHONY: all clean fclean re
