NAME    = ircserv

OBJ_DIR = obj/
SRC_DIR = src/
INC_DIR = inc/

SRC		= main.cpp Channel.cpp Client.cpp IrcMessageBuilder.cpp ServerCore.cpp ServerConnection.cpp ServerCommands.cpp ServerCommandsAuth.cpp ServerCommandsChannel.cpp
SRCS	= $(addprefix $(SRC_DIR), $(SRC))
OBJ		= $(addprefix $(OBJ_DIR),$(SRC:.cpp=.o))
DEPS	= $(OBJ:.o=.d) # Fichiers de dépendances

CC      = c++
CFLAGS  = -Wall -Wextra -Werror -std=c++98 -I $(INC_DIR)
DEPS_FLAGS = -MMD -MP # Flags pour la génération automatique des dépendances

DEBUG   = -gdwarf-2 -fsanitize=address
RM      = rm -f

RED     = \033[1;31m
GREEN   = \033[1;32m
YELLOW  = \033[1;33m
CYAN    = \033[1;36m
NC      = \033[0m

all: $(NAME)

$(NAME): $(OBJ)
	@echo "$(YELLOW)Compiling $(NAME)...$(NC)"
	@$(CC) $(CFLAGS) -o $(NAME) $(OBJ)
	@echo "$(GREEN)$(NAME) has been successfully compiled!$(NC)"

$(OBJ_DIR)%.o: $(SRC_DIR)%.cpp
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(DEPS_FLAGS) -c $< -o $@

$(OBJ): | $(OBJ_DIR)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

clean:
	@echo "$(YELLOW)Cleaning object files and dependencies...$(NC)"
	@$(RM) $(OBJ)
	@$(RM) $(DEPS)
	@$(RM) -r $(OBJ_DIR)
	@echo "$(CYAN)Object files and dependencies have been cleaned!$(NC)"

fclean: clean
	@echo "$(YELLOW)Full cleaning...$(NC)"
	@$(RM) $(NAME)
	@echo "$(CYAN)$(NAME) has been removed!$(NC)"

re: fclean all

# Check leaks for MacOS
leaks_m:
	@echo "$(YELLOW)Checking for memory leaks...$(NC)"
	leaks -atExit -- ./$(NAME) 65000 1234

# Check leaks for Linux
leaks_l:
	@echo "$(YELLOW)Checking for memory leaks...$(NC)"
	valgrind --leak-check=full ./$(NAME) || true
	sleep 5
	valgrind --leak-check=full ./$(NAME) 65000 1234


# Debug mode, fsanitize=address + lldb/gdb
debug: fclean
	@echo "$(YELLOW)Compiling $(NAME) in debug mode...$(NC)"
	@$(CC) $(CFLAGS) $(DEBUG) -o $(NAME) $(SRCS)
	@echo "$(GREEN)$(NAME) has been successfully compiled in debug mode!$(NC)"

# Inclusion des fichiers de dépendances
-include $(DEPS)

killserver:
	@echo "$(RED)Fermeture des serveurs IRC sur le port 65000...$(NC)"
	@lsof -ti tcp:65000 | xargs -r kill -9 || true
	@echo "$(GREEN)Serveur(s) arrêté(s) !$(NC)"

.PHONY: clean fclean re all leaks_l leaks_m debug killserver