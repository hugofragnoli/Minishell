/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 12:35:39 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 17:11:43 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <curses.h>
# include <dirent.h>
# include <errno.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <string.h>
# include <sys/ioctl.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <term.h>
# include "../libft/libft.h"
# include "enum.h"
# include "macros.h"
# include "structs.h"

extern int	g_signal;

// main.c
int			main(int argc, char *argv[], char *env[]);

// clean_shell.c
void		clean_shell(t_shell *sh);
void		another_one(t_shell *sh);
void		clean_pipes(t_shell *sh);

/* -------------- BUILT-INS --------------- */

// cd.c
void		builtin_cd(t_shell *sh, t_cmd *cmd);

// echo.c
void		builtin_echo(t_shell *sh, t_cmd *cmd, int fd);

// env.c
void		builtin_env(t_shell *sh, t_cmd *cmd, int fd);
char		*env_get_entry(t_shell *sh, char *key);
char		*env_get_value(t_shell *sh, char *key);

// exit.c
void		builtin_exit(t_shell *sh, t_cmd *cmd);

// export.c
void		builtin_export(t_shell *sh, t_cmd *cmd, int fd);
void		print_export(t_shell *sh, char **env, int fd);

// export_utils.c
void		env_export2(t_shell *sh, char *key, char *val);
void		env_export(t_shell *sh, char *entry);

// pwd.c
void		builtin_pwd(t_shell *sh, t_cmd *cmd, int fd);

// unset.c
void		builtin_unset(t_shell *sh, t_cmd *cmd);
void		env_unset(t_shell *sh, char *key);

/* ------------- CHECK ENTRY -------------- */

// check_entry.c
bool		check_entry(char *line);
void		init_i_and_j(int *i, int *j);

// check_entry1.c
bool		is_logic_operator(char c);
bool		return_quotes_error(char *line);
bool		check_paren_valid(char *line);
bool		check_valid_pipes(char *line);
bool		single_operators_last(char *line);

// check_entry2.c
bool		error_operators_double(char *line);
bool		logic_operator_at_end(char *line);
bool		redir_then_nothing(char *line);
bool		invalids_operators(char *line);
bool		too_much_redir(char *line);

// check_entry3.c
bool		operator_follow_redir(char *line);
bool		operator_in_first(char *line);
bool		operators_in_first(char *line);
bool		and_or_last(char *line);
bool		triple_operator_last(char *line);

// check_entry4.c
bool		handle_triple_infile(char *line);
bool		double_operators_last(char *line);
bool		handle_redir_chelou(char *line);
bool		handle_parenthesis_complex(char *line);

/* -------------- SIGNALS --------------- */

// signal.c
void		handle_sigint(int sig);
void		setup_shell_signals(void);
void		setup_child_signals(void);
void		setup_heredoc_signals(void);
void		handle_heredoc_sigint(int signal);

// signal2.c
void		handle_heredoc_eof(char *delim);
void		handle_ctrl_d(t_shell *sh);
void		handle_child_sigint(int sig);

/* ---------------- UTILS ----------------- */

// error.c
void		init_error(t_shell *sh, char *error);
bool		is_subshell(t_token *tokens);

// free_lst_cmds.c
void		free_cmds(t_token **head);
void		free_cmd_struct(t_cmd *cmd);
void		free_redir(t_redir *redir);
void		free_pipelines(t_pipeline **pipelines);

// heredocs_utils.c
void		write_lines_in_here_doc(char *cur_line, int fd);
void		get_random_filename(char *file_name);

// lst_utils.c
t_token		*ft_lstnew(t_type type, char *token);
void		ft_lstadd_back(t_token **head, t_token *node);
int			ft_lstsize(t_token *head);
t_token		*ft_lstlast(t_token *node);
void		ft_lstclear(t_token **head);

// parser_utils.c
bool		is_logic_tk(t_type type);
bool		is_cmd_arg_tk(t_type type);
bool		is_redir_tk(t_type type);
bool		handle_ambiguous_redir(t_token **save);
void		init_things(int *i, int *j, t_token **token);

// redir_utils.c
int			open_infile(char *file, t_type type);
int			open_outfile(char *file, t_type type);

// set_readline.c
char		*update_rl_string(t_shell *sh);
char		*set_location(void);

/* ---------------- LEXER ----------------- */

// expander.c
char		*expand_env(t_lexer *lexer, char *chunk);

// lexer.c
void		lexer(t_shell *sh, char *prompt);
char		*check_prompt(t_shell *sh, char *prompt);
void		lexer_main(t_lexer *lexer);
void		flush_token(t_lexer *lexer, char *token, t_type type);

// quotes_handler.c
t_qtstatus	manage_quotes(char *str, t_quote *analysis);

// quotes_utils.c
bool		quotes_in_quotes(char *str);
int			which_quotes_in_first(char *str);
void		update_quotes_state(t_qtstate *state, char c);

// quotes_utils2.c
int			count_sing_quotes(const char *line);
int			count_double_quotes(const char *line);
int			count_total_quotes(char *line);
void		init_qt_state(t_qtstate *state);

// tokens_special.c
void		token_special(t_lexer *lexer, char c);
void		token_subshell(t_lexer *lexer);
void		token_ampersand(t_lexer *lexer);
void		token_pipe_or(t_lexer *lexer);

// tokens.c
void		token_cmd(t_lexer *lexer);
bool		is_arg_token(t_token *last);
void		token_redir(t_lexer *lexer);

// wildcards_utils.c
char		**get_matching_files(const char *pattern);

// wildcards.c
char		*expand_wildcard(t_lexer *lexer, char *chunk);

// word_parser.c
char		*get_formated_content(t_lexer *lexer, char *input);
char		*get_chunk(t_lexer *lexer, char *input);
char		*append_chunk(char *word, char *chunk);
char		*handle_word(t_lexer *lexer, char *input);
char		*handle_quoted_part(t_lexer *lexer, char *input);

/* ----------------- PARSER ----------------- */

// ast_utils.c
void		free_token(t_token *token);
void		free_tokens(t_token *head);
void		free_ast(t_ast *node, int i);
void		split_tokens(t_token *tokens, t_token *operator,
				t_token **left_part, t_token **right_part);

// ast_utils2.c
int			get_token_priority(t_token *token);
t_token		*find_highest_priority_operator(t_token *tokens, int par_depth);
int			get_node_type(t_token *token);

// ast.c
t_ast		*build_ast(t_token *tokens);
t_ast		*build_subtree(t_token *part);

// cmd_configs.c
void		new_cmd_config(t_token **head, t_token *start, t_token *end);
char		**malloc_cmd_args(t_token *start, t_token *end);
void		add_cmd_config(t_token *token, t_cmd *cmd);

// cmd_redirections.c
void		add_redirection(t_token *token, t_cmd *cmd);
void		new_file(char *value, t_redir **head, t_type redir);
t_redir		*new_redir_node(char *value, t_type redir);

// create_cmd_node.c
t_ast		*create_cmd_node(t_token *tokens);

// handle_subshell.c
t_token		*extract_subshell_tokens(
				t_token *open, t_token **after, int par_level);
t_ast		*create_subshell_node(t_ast *subtree);
t_ast		*handle_subshell(t_token *tokens);

// here_docs.c
void		manage_here_docs(t_token *token);
void		init_here_doc_fill(t_redir *node);
void		fill_here_doc(int fd, char *delim);

// parser.c
void		parser(t_shell *sh);
void		save_token_list(t_shell *sh);
void		make_cmd_configs(t_token **head, t_token *tokens);
void		consume_token(t_token **head, t_token *token);
int			check_error_lexer(t_token *tokens);

// parsing_post_lexer.c
bool		check_pipe_parenthesis(t_token *tokens);
bool		check_if_cmd(t_token *tokens);

/* -------------- EXEC --------------- */

// exec_ast.c
void		execute_ast_node(t_shell *sh, t_ast *node);
void		execute_ast(t_shell *sh, t_ast *root);

// exec_builtin.c
bool		is_builtin_exec(t_shell *sh, t_cmd *cmd);
bool		exec_builtin(t_shell *sh, t_cmd *cmd, int fd);
bool		is_builtin(char *cmd);
int			get_builtin_redir_fd(t_redir *head);

// exec_nodes.c
void		exec_subshell(t_shell *sh, t_ast *subshell);
void		exec_and(t_shell *sh, t_ast *node);
void		exec_or(t_shell *sh, t_ast *node);
void		exec_pipeline(t_shell *sh, t_ast *pipe_node);

// exec_pipeline.c
void		pipex(t_shell *sh, t_cmd **cmds, int count);
void		exec_pipe_cmd(t_shell *sh, t_cmd **cmds, int index);
void		handle_fork_builtin(t_shell *sh, t_cmd *cmd);
void		set_pipes(t_shell *sh, t_redir *redir, int index);
void		wait_pipe_cmd(t_shell *sh, pid_t pid, int count);

// exec_single_cmd.c
void		exec_cmd(t_shell *sh, t_cmd *cmd);
void		wait_cmd(t_shell *sh, pid_t pid);

// exec_utils.c
char		**get_path(char **env);
void		ft_dup2(int fd1, int fd2);
int			test_access_exec(const char *cmd_path);

// exec_utils.c
char		**get_path(char **env);
void		ft_dup2(int fd1, int fd2);
int			test_access_exec(const char *cmd_path);

// exit_fork_clean.c
void		fork_exit(t_shell *sh, t_cmd *cmd);
void		handle_execve_fail(t_shell *sh, t_cmd *cmd);

// file_redirections.c
bool		handle_file_redir(t_cmd *cmd, int fd_in, int fd_out);
int			handle_file(
				int fd, char *value, t_type type, int (*f)(char *, t_type));

// parse_cmd.c
bool		find_cmd_path(t_shell *sh, t_cmd *cmd);
bool		assemble_cmd(t_shell *sh, t_cmd *cmd, char **path);

// pipes_utils.c
int			collect_pipeline_cmds(t_ast *node, t_cmd **cmds, int idx);
int			count_pipeline_cmds_rec(t_ast *node);

// pipes.c
bool		create_pipes(t_shell *sh, int count);
void		pipe_error(t_shell *sh, int fail_index, bool close_at_index);

#endif
