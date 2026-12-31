#include "minishell.h"

static int	handle_word(t_cmd *curr, t_token *token, t_cmd **head)
{
	if (cmd_add_arg(curr, token->value, token->quote))
	{
		cmd_clear(head);
		return (1);
	}
	return (0);
}

static int	handle_pipe(t_cmd **curr, t_cmd **head)
{
	(*curr)->pipe_to_next = 1;
	(*curr)->next = cmd_new();
	if (!(*curr)->next)
	{
		cmd_clear(head);
		return (1);
	}
	*curr = (*curr)->next;
	return (0);
}

static int	handle_redir(t_cmd *curr, t_token **tok, t_cmd **head)
{
	t_token_type	type;
	t_redir			*redir;

	type = (*tok)->type;
	*tok = (*tok)->next;
	if (!*tok || (*tok)->type != WORD)
	{
		cmd_clear(head);
		return (1);
	}
	redir = redir_new(type, (*tok)->value);
	if (!redir)
	{
		cmd_clear(head);
		return (1);
	}
	redir_add_back(&curr->redir, redir);
	return (0);
}

static int handle_paren(t_cmd *curr, t_token **tok, t_cmd **head)
{
	*tok = (*tok)->next;
	curr->sub = parse_list(tok);
	if (!curr->sub)
	{
		cmd_clear(head);
		return (1);
	}
	return (0);
}

t_cmd *parse_tokens(t_token **tok)
{
	t_cmd *head;
	t_cmd *curr;

	head = cmd_new();
	if (!head)
		return (NULL);
	curr = head;
	while (*tok && (*tok)->type != AND && (*tok)->type != OR && (*tok)->type != RPAREN)
	{
		if ((*tok)->type == WORD && handle_word(curr, *tok, &head))
			return (NULL);
		else if (is_redirection((*tok)->type) && handle_redir(curr, tok, &head))
			return (NULL);
		else if ((*tok)->type == PIPE && handle_pipe(&curr, &head))
			return (NULL);
		else if ((*tok)->type == LPAREN && handle_paren(curr, tok, &head))
			return (NULL);
		*tok = (*tok)->next;
	}
	return (head);
}
