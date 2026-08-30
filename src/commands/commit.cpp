#include "../repository.h"
#include "../index.h"
#include <fstream>
#include <iostream>
#include <map>
#include <string>

std::string createTree(
    const std::map<std::string, std::string> &entries,
    const std::string &objectsDir);

std::string createCommit(
    const std::string &treeHash,
    const std::string &parentHash,
    const std::string &message,
    const std::string &objectsDir);

std::string getCurrentBranch(
    const std::string &gitDir)
{
    std::ifstream headFile(
        gitDir + "/HEAD");

    if (!headFile)
    {
        return "main";
    }

    std::string head;
    std::getline(headFile, head);

    const std::string prefix = "ref: refs/heads/";

    if (head.find(prefix) == 0)
    {
        return head.substr(prefix.length());
    }

    return "main";
}

std::string getParentCommit(
    const std::string &gitDir,
    const std::string &branch)
{
    std::ifstream refFile(
        gitDir + "/refs/heads/" + branch);

    if (!refFile)
    {
        return "";
    }

    std::string hash;
    std::getline(refFile, hash);

    return hash;
}

void commitCommand(
    const std::string &message)
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cerr << "Not a ZeroGit repository.\n";
        return;
    }

    Index index(".");

    const auto &entries =
        index.getEntries();

    if (entries.empty())
    {
        std::cerr << "Nothing to commit.\n";
        return;
    }

    std::string treeHash =
        createTree(
            entries,
            repo.getObjectsDir());

    if (treeHash.empty())
    {
        std::cerr << "Error: Could not create tree.\n";
        return;
    }

    std::string branch =
        getCurrentBranch(
            repo.getGitDir());

    std::string parentHash =
        getParentCommit(
            repo.getGitDir(),
            branch);

    std::string commitHash =
        createCommit(
            treeHash,
            parentHash,
            message,
            repo.getObjectsDir());

    if (commitHash.empty())
    {
        std::cerr << "Error: Could not create commit.\n";
        return;
    }

    std::ofstream refFile(
        repo.getGitDir() +
        "/refs/heads/" +
        branch);

    if (!refFile)
    {
        std::cerr << "Error: Could not update branch.\n";
        return;
    }

    refFile << commitHash << "\n";

    std::cout << "[" << branch << " "
              << commitHash << "] "
              << message << "\n";
}
