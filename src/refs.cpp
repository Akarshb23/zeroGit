#include <filesystem>
#include <fstream>
#include <string>
namespace fs = std::filesystem;
void updateRef(
    const std::string &repoPath,
    const std::string &branch,
    const std::string &commitHash)
{
    fs::path refPath =
        fs::path(repoPath) /
        ".zerogit" /
        "refs" /
        "heads" /
        branch;
    fs::create_directories(refPath.parent_path());

    std::ofstream file(refPath);

    if (!file)
    {
        return;
    }

    file << commitHash << "\n";
}

std::string getRef(
    const std::string &repoPath,
    const std::string &branch)
{
    fs::path refPath =
        fs::path(repoPath) /
        ".zerogit" /
        "refs" /
        "heads" /
        branch;

    std::ifstream file(refPath);

    if (!file)
    {
        return "";
    }

    std::string hash;
    std::getline(file, hash);

    return hash;
}
