#include "../repository.h"
#include <fstream>
#include <iostream>
#include <string>

std::string getRef(
    const std::string &repoPath,
    const std::string &branch);

void updateRef(
    const std::string &repoPath,
    const std::string &branch,
    const std::string &commitHash);

void branchCommand(
    const std::string &branch)
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cerr << "Not a ZeroGit repository.\n";
        return;
    }

    if (branch.empty())
    {
        std::cerr << "Error: branch name cannot be empty.\n";
        return;
    }

    if (!getRef(".", branch).empty())
    {
        std::cerr << "Error: branch '"
                  << branch
                  << "' already exists.\n";
        return;
    }

    std::ifstream headFile(
        repo.getGitDir() + "/HEAD");

    if (!headFile)
    {
        std::cerr << "Error: HEAD not found.\n";
        return;
    }

    std::string head;
    std::getline(headFile, head);

    const std::string prefix =
        "ref: refs/heads/";

    if (head.rfind(prefix, 0) != 0)
    {
        std::cerr << "Error: invalid HEAD.\n";
        return;
    }

    std::string currentBranch =
        head.substr(prefix.length());

    std::string currentHash =
        getRef(".", currentBranch);

    if (currentHash.empty())
    {
        std::cerr << "Error: current branch has no commits.\n";
        return;
    }

    updateRef(
        ".",
        branch,
        currentHash);

    std::cout << "Created branch '"
              << branch
              << "'.\n";
}
