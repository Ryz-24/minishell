#include "minishell.h"

static t_node *node_new(t_token_type type, t_node *left, t_node *right)
{
    t_node *node;

    node = malloc(sizeof(t_node));
    if (!node)
        return (NULL);
    node->type = type;
    node->cmds = NULL;
    node->left = left;
    node->right = right;
    return (node);
}

static t_node *parse_pipeline(t_token **tok)
{
    t_node *node;

    node = node_new(PIPE, NULL, NULL);
    if (!node)
        return (NULL);
    node->cmds = parse_tokens(tok);
    if (!node->cmds)
    {
        free(node);
        return (NULL);
    }
    return (node);
}

t_node *parse_list(t_token **tok)
{
    t_node *left;
    t_node *right;
    t_node *node;
    t_token_type type;

    left = parse_pipeline(tok);
    while (left && *tok && (*tok)->type != RPAREN)
    {
        type = (*tok)->type;
        *tok = (*tok)->next;
        right = parse_pipeline(tok);
        node = NULL;
        if (right)
            node = node_new(type, left, right);
        if (!node)
        {
            tree_clear(left);
            tree_clear(right);
        }
        left = node;
    }
    return (left);
}

void tree_clear(t_node *node)
{
    if (!node)
        return;
    tree_clear(node->left);
    tree_clear(node->right);
    cmd_clear(&node->cmds);
    free(node);
}