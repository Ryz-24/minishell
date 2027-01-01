#include "minishell.h"

int exec_tree(t_node *node, char ***envp)
{
    int status;

    if (node->type == PIPE)
    {
        if (expand_commands(node->cmds, *envp))
            g_exit_status = 1;
        else
            g_exit_status = execute_all(node->cmds, envp);
        return (g_exit_status);
    }
    status = exec_tree(node->left, envp);
    if (status == 130)
        return (status);
    if (node->type == AND && status == 0)
        return (exec_tree(node->right, envp));
    if (node->type == OR && status != 0)
        return (exec_tree(node->right, envp));
    return (status);
}

int open_tree_heredocs(t_node *node)
{
    if (!node)
        return (0);
    if (open_tree_heredocs(node->left) || open_tree_heredocs(node->right))
        return (1);
    return (open_heredocs(node->cmds));
}
