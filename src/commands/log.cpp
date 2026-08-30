#include "../repository.h"

#include <fstream>
#include <iostream>
#include <string>

void logCommand()
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cout << "Not a ZeroGit repository.\n";
        return;
    }

    std::ifstream headFile(
        repo.getGitDir() + "/HEAD");

    if (!headFile)
    {
        std::cout << "No commits yet.\n";
        return;
    }

    std::string head;
    std::getline(headFile, head);

    if (head.rfind("ref: ", 0) != 0)
    {
        std::cout << "No commits yet.\n";
        return;
    }

    std::string refPath =
        repo.getGitDir() + "/" + head.substr(5);

    std::ifstream refFile(refPath);

    if (!refFile)
    {
        std::cout << "No commits yet.\n";
        return;
    }

    std::string commitHash;
    std::getline(refFile, commitHash);

    if (commitHash.empty())
    {
        std::cout << "No commits yet.\n";
        return;
    }

    std::cout << "commit " << commitHash << "\n";
}
