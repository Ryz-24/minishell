#include "minishell.h"
#include <dirent.h>

static int match(char *pattern, char *name)
{
    if (*pattern == '\0')
        return (*name == '\0');
    if (*pattern == STAR)
        return (match(pattern + 1, name) || (*name && match(pattern, name + 1)));
    return (*pattern == *name && match(pattern + 1, name + 1));
}

static void sort_from(char **argv, int start)
{
    int i;
    char *tmp;

    i = start;
    while (argv[i] && argv[i + 1])
    {
        if (ft_strcmp(argv[i], argv[i + 1]) > 0)
        {
            tmp = argv[i];
            argv[i] = argv[i + 1];
            argv[i + 1] = tmp;
            i = start;
        }
        else
            i++;
    }
}

static int read_matches(t_cmd *cmd, char *word)
{
    DIR *dir;
    struct dirent *entry;
    int fail;

    dir = opendir(".");
    if (!dir)
        return (0);
    fail = 0;
    entry = readdir(dir);
    while (entry && !fail)
    {
        if ((entry->d_name[0] != '.' || word[0] == '.') && match(word, entry->d_name))
            fail = cmd_add_arg(cmd, entry->d_name, NO_QUOTE);
        entry = readdir(dir);
    }
    closedir(dir);
    return (fail);
}

void restore_stars(char *word)
{
    int i;

    i = 0;
    while (word[i])
    {
        if (word[i] == STAR)
            word[i] = '*';
        i++;
    }
}

int add_word(t_cmd *cmd, char *word)
{
    int start;

    start = argv_len(cmd->argv);
    if (ft_strchr(word, STAR) && read_matches(cmd, word))
        return (1);
    if (argv_len(cmd->argv) > start)
    {
        sort_from(cmd->argv, start);
        return (0);
    }
    restore_stars(word);
    return (cmd_add_arg(cmd, word, NO_QUOTE));
}
