/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 12:41:42 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 17:39:09 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static void	init_minishell(t_shell *sh, int argc, char *env[]);
static void	init_copy_env(t_shell *sh, char *env[]);
static void	init_add_missing_var_env(t_shell *sh);
static void	update_shlvl(t_shell *sh, char *cur_val);

int	g_signal;

int	main(int argc, char *argv[], char *env[])
{
	t_shell	sh;

	(void)argv;
	init_minishell(&sh, argc, env);
	setup_shell_signals();
	while (42)
	{
		sh.rl_string = update_rl_string(&sh);
		sh.input = readline(sh.rl_string);
		lexer(&sh, sh.input);
		parser(&sh);
		sh.root = build_ast(sh.tokens);
		signal(SIGINT, SIG_IGN);
		execute_ast(&sh, sh.root);
		another_one(&sh);
	}
	return (0);
}

static void	init_minishell(t_shell *sh, int argc, char *env[])
{
	if (argc > 1)
	{
		printf("Only ./minishell accepted, no args.\n");
		exit(EXIT_FAILURE);
	}
	if (!isatty(0) || !isatty(1) || !isatty(2))
	{
		printf("Standard I/O redirection is not allowed. Aborting.\n");
		exit(EXIT_FAILURE);
	}
	g_signal = 0;
	ft_bzero(sh, sizeof (t_shell));
	init_copy_env(sh, env);
}

/* Make local copy of env */
static void	init_copy_env(t_shell *sh, char *env[])
{
	size_t	i;

	i = ft_arraylen((void **)env);
	sh->env = ft_calloc(i + 1, sizeof(char *));
	if (!sh->env)
		init_error(sh, "env: ft_calloc");
	i = 0;
	while (env && env[i])
	{
		sh->env[i] = ft_strdup(env[i]);
		if (!sh->env[i])
			init_error(sh, "env: ft_strdup");
		i++;
	}
	sh->loc = set_location();
	init_add_missing_var_env(sh);
}

/* Look for missing env var and add them */
static void	init_add_missing_var_env(t_shell *sh)
{
	char	cwd[500];
	char	*shlvl;

	shlvl = env_get_value(sh, "SHLVL");
	getcwd(cwd, sizeof (cwd));
	if (!env_get_entry(sh, "PATH"))
		env_export2(sh, "PATH", "/usr/sbin:/usr/bin:/sbin:/bin");
	if (!env_get_entry(sh, "_"))
		env_export2(sh, "_", "/usr/bin/env");
	if (!env_get_entry(sh, "TERM"))
		env_export2(sh, "TERM", "xterm-256color");
	if (!env_get_entry(sh, "LOGNAME"))
		env_export2(sh, "LOGNAME", "OSS-117");
	if (!env_get_entry(sh, "HOSTNAME"))
		env_export2(sh, "HOSTNAME", "SCEP");
	if (!env_get_entry(sh, "PWD"))
		env_export2(sh, "PWD", cwd);
	if (!env_get_entry(sh, "OLDPWD"))
		env_export2(sh, "OLDPWD", cwd);
	if (shlvl)
		update_shlvl(sh, shlvl);
}

static void	update_shlvl(t_shell *sh, char *cur_val)
{
	int		val;
	char	*new;

	val = ft_atoi(cur_val) + 1;
	new = ft_itoa(val);
	if (!new)
		return ;
	else
	{
		env_export2(sh, "SHLVL", new);
		free(new);
	}
}
