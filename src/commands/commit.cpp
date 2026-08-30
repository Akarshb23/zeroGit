#include "../repository.h"
#include "../hash.h"

#include <fstream>
#include <iostream>
#include <string>

void commitCommand(const std::string &message)
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cerr << "Not a ZeroGit repository.\n";
        return;
    }

    std::string commitData =
        "message: " + message + "\n";

    std::string commitHash = sha1(commitData);

    std::ofstream refFile(
        repo.getGitDir() + "/refs/heads/main");

    if (!refFile)
    {
        std::cerr << "Error: cannot update branch.\n";
        return;
    }

    refFile << commitHash << "\n";

    std::cout << "[main " << commitHash << "] "
              << message << "\n";
}
