/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_readline.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 17:22:00 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 17:39:10 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	init_vars(t_shell *sh, t_readline *vars);
static bool	manage_cwd(t_readline *vars);
static char	*assemble_prompt(t_readline *vars, char *color);

char	*update_rl_string(t_shell *sh)
{
	t_readline	vars;

	if (init_vars(sh, &vars) == false)
		return (ft_strdup(RL_PS1));
	if (manage_cwd(&vars) == false)
		return (ft_strdup(RL_PS1));
	if (sh->exit_code == 0)
		vars.tmp = assemble_prompt(&vars, GREEN);
	else
		vars.tmp = assemble_prompt(&vars, RED);
	free(vars.cwd);
	return (vars.tmp);
}

static bool	init_vars(t_shell *sh, t_readline *vars)
{
	ft_bzero((void *)vars, sizeof(t_readline));
	vars->logname = env_get_value(sh, "LOGNAME");
	vars->hostname = sh->loc;
	vars->cwd = getcwd(NULL, 0);
	if (!vars->cwd)
		return (false);
	if (!vars->logname || !vars->hostname)
	{
		free(vars->cwd);
		return (false);
	}
	return (true);
}

static bool	manage_cwd(t_readline *vars)
{
	char		*start;
	char		*ret;

	start = ft_strrchr(vars->cwd, '/') + 1;
	if (!start)
	{
		free(vars->cwd);
		return (false);
	}
	ret = ft_strdup(start);
	if (!ret)
	{
		free(vars->cwd);
		return (false);
	}
	free(vars->cwd);
	vars->cwd = ret;
	return (true);
}

char	*set_location(void)
{
	int		fd;
	char	*save;
	char	*ret;
	int		val;

	fd = open("/etc/hostname", O_RDONLY);
	if (fd == -1)
		return (NULL);
	save = get_next_line(fd);
	close(fd);
	if (!save)
		return (NULL);
	val = ft_firstchar(save, '.');
	if (val == -1)
	{
		ret = ft_strtrim(save, "\n");
		free(save);
		return (ret);
	}
	else
	{
		ret = ft_substr(save, 0, (size_t)val);
		free(save);
		return (ret);
	}
}

static char	*assemble_prompt(t_readline *vars, char *color)
{
	char	buf[2000];

	buf[0] = '\0';
	ft_strlcat(buf + ft_strlen(buf), color, sizeof(buf) - ft_strlen(buf));
	ft_strlcat(buf + ft_strlen(buf), "[", sizeof(buf) - ft_strlen(buf));
	ft_strlcat(buf + ft_strlen(buf), "\033[0m", sizeof(buf) - ft_strlen(buf));
	ft_strlcat(buf + ft_strlen(buf), vars->logname,
		sizeof(buf) - ft_strlen(buf));
	ft_strlcat(buf + ft_strlen(buf), color, sizeof(buf) - ft_strlen(buf));
	ft_strlcat(buf + ft_strlen(buf), "@", sizeof(buf) - ft_strlen(buf));
	ft_strlcat(buf + ft_strlen(buf), "\033[0m", sizeof(buf) - ft_strlen(buf));
	ft_strlcat(buf + ft_strlen(buf), vars->hostname,
		sizeof(buf) - ft_strlen(buf));
	ft_strlcat(buf + ft_strlen(buf), color, sizeof(buf) - ft_strlen(buf));
	ft_strlcat(buf + ft_strlen(buf), " ", sizeof(buf) - ft_strlen(buf));
	ft_strlcat(buf + ft_strlen(buf), "\033[0m", sizeof(buf) - ft_strlen(buf));
	ft_strlcat(buf + ft_strlen(buf), vars->cwd, sizeof(buf) - ft_strlen(buf));
	ft_strlcat(buf + ft_strlen(buf), color, sizeof(buf) - ft_strlen(buf));
	ft_strlcat(buf + ft_strlen(buf), "]$ ", sizeof(buf) - ft_strlen(buf));
	ft_strlcat(buf + ft_strlen(buf), "\033[0m", sizeof(buf) - ft_strlen(buf));
	return (ft_strdup(buf));
}
