#include "minishell.h"

char	*get_env_value(char *name, char **envp)
{
	int		i;
	int		len;

	if (!name || !envp)
		return (NULL);
	len = ft_strlen(name);
	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], name, len) == 0 && envp[i][len] == '=')
			return (ft_strdup(envp[i] + len + 1));
		i++;
	}
	return (NULL);
}

static int has_quotes(char *word)
{
	return (ft_strchr(word, '"') || ft_strchr(word, '\''));
}

static int expand_argv(t_cmd *cmd, char **envp)
{
	int i;
	int fail;
	char *new;
	char **old;

	if (!cmd->argv)
		return (0);
	old = cmd->argv;
	cmd->argv = NULL;
	i = 0;
	fail = 0;
	while (old[i] && !fail)
	{
		new = expand_string(old[i], envp);
		if (!new)
			fail = 1;
		else if (new[0] || has_quotes(old[i]))
			fail = add_word(cmd, new);
		free(new);
		i++;
	}
	ft_free_split(old);
	return (fail);
}

static int	expand_redirs(t_cmd *cmd, char **envp)
{
	t_redir	*r;
	char	*new;

	r = cmd->redir;
	while (r)
	{
		if (r->type != HEREDOC)
		{
			new = expand_string(r->file, envp);
			if (!new)
				return (1);
			restore_stars(new);
			free(r->file);
			r->file = new;
		}
		r = r->next;
	}
	return (0);
}

int	expand_commands(t_cmd *cmds, char **envp)
{
	while (cmds)
	{
		if (expand_argv(cmds, envp))
			return (1);
		if (expand_redirs(cmds, envp))
			return (1);
		cmds = cmds->next;
	}
	return (0);
}
