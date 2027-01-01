#include "minishell.h"

static t_node *lex_and_parse(char *line)
{
	t_token *tokens;
	t_token *curr;
	t_node *tree;

	tokens = lexer(line);
	if (!tokens)
		return (NULL);
	if (check_syntax(tokens))
	{
		token_clear(&tokens);
		g_exit_status = 2;
		return (NULL);
	}
	curr = tokens;
	tree = parse_list(&curr);
	token_clear(&tokens);
	return (tree);
}

void process_input(char *line, char ***envp)
{
	t_node *tree;
	int status;

	if (check_quotes(line) == 1)
	{
		ft_putendl_fd("minishell: unclosed quotes", STDERR_FILENO);
		g_exit_status = 2;
		return;
	}
	tree = lex_and_parse(line);
	if (!tree)
		return;
	status = g_exit_status;
	if (!open_tree_heredocs(tree))
	{
		g_exit_status = status;
		exec_tree(tree, envp);
	}
	tree_clear(tree);
}

char **copy_env(char **envp)
{
	int i;
	char **env;

	i = 0;
	while (envp[i])
		i++;
	env = malloc(sizeof(char *) * (i + 1));
	if (!env)
		return (NULL);
	i = 0;
	while (envp[i])
	{
		env[i] = ft_strdup(envp[i]);
		if (!env[i])
		{
			ft_free_split(env);
			return (NULL);
		}
		i++;
	}
	env[i] = NULL;
	return (env);
}
