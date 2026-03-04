/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 21:45:25 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 12:15:42 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	handle_cd_error(t_shell *sh, t_cmd *cmd);

void	builtin_cd(t_shell *sh, t_cmd *cmd)
{
	char	wd_buf[500];
	char	*new_cwd;

	if (handle_cd_error(sh, cmd) == true)
		return ;
	new_cwd = cmd->exec_args[1];
	getcwd(wd_buf, sizeof(wd_buf));
	if (!new_cwd)
	{
		ft_printf(STDERR_FILENO, "minishell: cd: missing argument\n");
		sh->exit_code = 1;
		return ;
	}
	if (chdir(new_cwd) != 0)
	{
		perror("minishell: cd");
		sh->exit_code = 1;
		return ;
	}
	sh->exit_code = 0;
	env_export2(sh, "OLDPWD", wd_buf);
	getcwd(wd_buf, sizeof(wd_buf));
	env_export2(sh, "PWD", wd_buf);
}

static bool	handle_cd_error(t_shell *sh, t_cmd *cmd)
{
	if (cmd->exec_args[2] != NULL)
	{
		ft_printf(STDERR_FILENO, "minishell: cd: too many arguments\n");
		sh->exit_code = 1;
		return (true);
	}
	return (false);
}
