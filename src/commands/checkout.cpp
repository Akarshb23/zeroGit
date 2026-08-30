#include "../repository.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

void checkoutCommand(const std::string &branch)
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cerr << "Not a ZeroGit repository.\n";
        return;
    }

    fs::path refPath =
        fs::path(repo.getGitDir()) /
        "refs" /
        "heads" /
        branch;

    if (!fs::exists(refPath))
    {
        std::cerr << "Error: branch '" << branch
                  << "' does not exist.\n";
        return;
    }

    std::ofstream headFile(
        fs::path(repo.getGitDir()) / "HEAD");

    if (!headFile)
    {
        std::cerr << "Error: cannot update HEAD.\n";
        return;
    }

    headFile << "ref: refs/heads/" << branch << "\n";

    std::cout << "Switched to branch '" << branch << "'.\n";
}
