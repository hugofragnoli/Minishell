/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   structs.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 12:35:42 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 15:27:00 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCTS_H
# define STRUCTS_H

typedef struct s_lexer
{
	size_t			i;
	char			*input;
	struct s_shell	*sh;
}	t_lexer;

typedef struct s_token
{
	t_type			type;
	char			*token;
	struct s_cmd	*cmd;
	struct s_token	*next;
	struct s_token	*previous;
}	t_token;

typedef struct s_qtstate
{
	bool	single_open;
	bool	double_open;
	int		i;
	char	first_quote;
}	t_qtstate;

typedef struct s_parstate
{
	bool	par_open;
	int		i;
}	t_parstate;

typedef struct s_redir
{
	t_type			redir;
	char			*value;
	struct s_redir	*next;
}	t_redir;

typedef struct s_quote
{
	bool		has_quotes;
	bool		needs_expansion;
	bool		is_nested;
	char		*content;
	t_qtstate	state;
}	t_quote;

typedef struct s_expand
{
	size_t	i;
	size_t	start;
	char	stash[2];
	char	*expanded;
	char	*var;
	char	*value;
	char	*tmp;
}	t_expand;

typedef struct s_cmd
{
	char	*exec_path;
	char	**exec_args;
	t_redir	*redir;
}	t_cmd;

typedef struct s_pipeline
{
	int		count;
	t_cmd	**cmds;
}	t_pipeline;

typedef struct s_ast
{
	t_type			type;
	t_nodetype		node_type;
	t_cmd			*cmd;
	struct s_ast	*left;
	struct s_ast	*right;
	t_pipeline		*pipeline;
}	t_ast;

typedef struct s_shell
{
	char	*rl_string;
	char	*input;
	char	*loc;
	char	**env;
	char	**path;
	int		**pipes;
	int		exit_code;
	t_token	*tokens;
	t_token	**save;
	t_ast	*root;
}	t_shell;

typedef struct s_readline
{
	char	*tmp;
	char	*logname;
	char	*hostname;
	char	*cwd;
	size_t	len;
}	t_readline;

#endif
