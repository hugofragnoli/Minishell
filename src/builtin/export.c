/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 10:47:47 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 12:15:42 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	check_export(char *arg);
static char	*print_key(t_shell *sh, int fd, char *str);

void	builtin_export(t_shell *sh, t_cmd *cmd, int fd)
{
	int		i;
	bool	error;

	i = 1;
	error = false;
	if (cmd->exec_args[i] == NULL)
		print_export(sh, sh->env, fd);
	while (cmd->exec_args[i])
	{
		if (check_export(cmd->exec_args[i]) == true)
		{
			error = true;
			i++;
			continue ;
		}
		if (ft_firstchar(cmd->exec_args[i], '=') != -1)
			env_export(sh, ft_strdup(cmd->exec_args[i]));
		i++;
	}
	if (error == true)
		sh->exit_code = 1;
	else
		sh->exit_code = 0;
}

static bool	check_export(char *arg)
{
	int	i;

	i = 0;
	if (arg && (!ft_isalpha(arg[i]) || arg[i] == '='))
	{
		ft_printf(STDERR_FILENO, EXPORT_ERR, arg);
		return (true);
	}
	i++;
	while (arg && arg[i] && arg[i] != '=')
	{
		if (arg && ((!ft_isalnum(arg[i]) && arg[i] != '_')))
		{
			ft_printf(STDERR_FILENO, EXPORT_ERR, arg);
			return (true);
		}
		i++;
	}
	return (false);
}

void	print_export(t_shell *sh, char **env, int fd)
{
	int		i;
	char	*tmp;

	i = 0;
	if (!env)
		printf("\n");
	while (env && env[i])
	{
		ft_printf(fd, "export ");
		tmp = print_key(sh, fd, env[i]);
		ft_printf(fd, "\"");
		if (tmp && tmp[0] != 0)
			ft_printf(fd, "%s", tmp);
		ft_printf(fd, "\"\n");
		i++;
	}
}

static char	*print_key(t_shell *sh, int fd, char *str)
{
	char	buf[100];
	int		len;

	len = ft_firstchar(str, '=');
	ft_strlcpy(buf, str, len + 1);
	ft_printf(fd, "%s=", buf);
	return (env_get_value(sh, buf));
}
