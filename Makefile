NAME = minishell
CC = cc
CFLAGS = -Wall -Wextra -Werror -g # -fsanitize=address,undefined -pedantic
LINK = -lreadline

MAKE = make --no-print-directory
MAKE_LIBFT = $(MAKE) -C libft/
LIBFT = libft/libft.a

SRCS =  \
src/clean_shell.c \
src/main.c \
src/builtin/cd.c \
src/builtin/echo.c \
src/builtin/env.c \
src/builtin/exit.c \
src/builtin/export.c \
src/builtin/export_utils.c \
src/builtin/pwd.c \
src/builtin/unset.c \
src/check_entry/check_entry.c \
src/check_entry/pre_parsing1.c \
src/check_entry/pre_parsing2.c \
src/check_entry/pre_parsing3.c \
src/check_entry/pre_parsing4.c \
src/exec/exec_ast.c \
src/exec/exec_builtin.c \
src/exec/exec_nodes.c \
src/exec/exec_pipeline.c \
src/exec/exec_single_cmd.c \
src/exec/exec_utils.c \
src/exec/exit_fork_clean.c \
src/exec/file_redirections.c \
src/exec/parse_cmd.c \
src/exec/pipes.c \
src/exec/pipes_utils.c \
src/lexer/expander.c \
src/lexer/lexer.c \
src/lexer/quotes_handler.c \
src/lexer/quotes_utils2.c \
src/lexer/quotes_utils.c \
src/lexer/tokens.c \
src/lexer/tokens_special.c \
src/lexer/wildcards.c \
src/lexer/wildcards_utils.c \
src/lexer/word_parser.c \
src/parser/ast.c \
src/parser/ast_utils2.c \
src/parser/ast_utils.c \
src/parser/cmd_configs.c \
src/parser/cmd_redirections.c \
src/parser/create_cmd_node.c \
src/parser/handle_subshell.c \
src/parser/here_docs.c \
src/parser/parser.c \
src/parser/parsing_post_lexer.c \
src/signals/signals2.c \
src/signals/signals.c \
src/utils/error.c \
src/utils/free_lst_cmds.c \
src/utils/here_docs_utils.c \
src/utils/lst_utils.c \
src/utils/parser_utils.c \
src/utils/redir_utils.c \
src/utils/set_readline.c \

OBJ_DIR = obj
OBJ = $(SRCS:%.c=$(OBJ_DIR)/%.o)

GREEN = \033[32m
YELLOW = \e[0;33m
RED = \e[0;31m
RESET = \033[0m

###########################################################################

all: $(NAME)

bonus: $(NAME)
	@cp minishell minishell_bonus

$(NAME): $(OBJ)
	@printf "$(GREEN)minishell obj ready ✅                      $(RESET)\n"
	@$(MAKE_LIBFT) all
	@$(CC) $(CFLAGS) $(OBJ) $(LIBFT) $(LINK) -o $(NAME)
	@printf "$(GREEN)minishell ready ✅$(RESET)\n"

$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	@printf "$(YELLOW)Compiling %-30s$(RESET)\r" "$<"
	@$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

clean:
	@$(MAKE_LIBFT) clean
	@printf "$(RED)libft objects deleted$(RESET)\n"
	@rm -rf $(OBJ_DIR)
	@printf "$(RED)minishell objects deleted$(RESET)\n"

fclean: clean
	@$(MAKE_LIBFT) fclean
	@printf "$(RED)libft.a deleted$(RESET)\n"
	@rm -f $(NAME)
	@rm -f minishell_bonus
	@printf "$(RED)minishell deleted$(RESET)\n"

re: fclean all

###########################################################################

norme:
	@clear
	@$(MAKE_LIBFT) norme
	@norminette src/* includes/*

valgrind:
	@valgrind --suppressions=readline.supp \
		--leak-check=full \
		--show-leak-kinds=all \
		--track-origins=yes \
		--track-fds=yes \
		--trace-children=yes \
		--trace-children-skip=/usr/bin/cat,/usr/bin/grep,/usr/bin/yes,/usr/bin/ls \
		./minishell

###########################################################################

.PHONY: all clean fclean re norme ascii
