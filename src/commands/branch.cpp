#include "../repository.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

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
        std::ifstream headFile(
            repo.getGitDir() + "/HEAD");

        std::string currentBranch;

        if (headFile)
        {
            std::string head;
            std::getline(headFile, head);

            const std::string prefix =
                "ref: refs/heads/";

            if (head.rfind(prefix, 0) == 0)
            {
                currentBranch =
                    head.substr(prefix.length());
            }
        }

        fs::path headsPath =
            fs::path(repo.getGitDir()) /
            "refs" /
            "heads";

        if (!fs::exists(headsPath))
        {
            std::cout << "No branches found.\n";
            return;
        }

        bool found = false;

        for (const auto &entry :
             fs::directory_iterator(headsPath))
        {
            if (!entry.is_regular_file())
            {
                continue;
            }

            found = true;

            std::string name =
                entry.path().filename().string();

            if (name == currentBranch)
            {
                std::cout << "* "
                          << name
                          << "\n";
            }
            else
            {
                std::cout << "  "
                          << name
                          << "\n";
            }
        }

        if (!found)
        {
            std::cout << "No branches found.\n";
        }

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
