#include "minishell.h"

static int syntax_err(char *msg)
{
	ft_putstr_fd("minishell: syntax error near unexpected token `",
				 STDERR_FILENO);
	ft_putstr_fd(msg, STDERR_FILENO);
	ft_putstr_fd("'\n", STDERR_FILENO);
	return (1);
}

static int is_connector(t_token_type type)
{
	return (type == PIPE || type == AND || type == OR);
}

static int ends_command(t_token *tok)
{
	return (tok && (tok->type == WORD || tok->type == RPAREN));
}

static int is_misplaced(t_token *prev, t_token *tok, int after_paren)
{
	if (prev && is_redirection(prev->type))
		return (tok->type != WORD);
	if (tok->type == WORD)
		return (after_paren);
	if (is_redirection(tok->type))
		return (0);
	if (tok->type == LPAREN)
		return (prev && prev->type != LPAREN && !is_connector(prev->type));
	return (!ends_command(prev));
}

int check_syntax(t_token *tok)
{
	t_token *prev;
	int depth;
	int after_paren;

	prev = NULL;
	depth = 0;
	after_paren = 0;
	while (tok)
	{
		if (is_misplaced(prev, tok, after_paren))
			return (syntax_err(tok->value));
		depth += (tok->type == LPAREN) - (tok->type == RPAREN);
		if (depth < 0)
			return (syntax_err(tok->value));
		if (tok->type == RPAREN)
			after_paren = 1;
		else if (is_connector(tok->type))
			after_paren = 0;
		prev = tok;
		tok = tok->next;
	}
	if (prev && (depth > 0 || !ends_command(prev)))
		return (syntax_err("newline"));
	return (0);
}