#include "../repository.h"
#include "../index.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

std::string createBlob(
    const std::string &content,
    const std::string &objectsDir);

void addCommand(const std::string &path)
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cerr << "Not a ZeroGit repository.\n";
        return;
    }

    fs::path p(path);
    if (!fs::exists(p))
    {
        std::cerr << "Error: Path does not exist: "
                  << path << "\n";
        return;
    }

    Index index(".");

    if (fs::is_regular_file(p))
    {
        // Add single file
        std::string filePath = path;
        // Normalize path
        for (char &c : filePath)
        {
            if (c == '\\')
            {
                c = '/';
            }
        }
        // Remove leading "./"
        if (filePath.rfind("./", 0) == 0) {
            filePath = filePath.substr(2);
        }
        if (repo.isIgnored(filePath)) {
            std::cout << "Ignored: " << path << " (by .zerogitignore)\n";
            return;
        }

        std::ifstream file(p, std::ios::binary);
        if (!file)
        {
            std::cerr << "Error: Cannot open file: "
                      << path << "\n";
            return;
        }

        std::string content(
            (std::istreambuf_iterator<char>(file)),
            std::istreambuf_iterator<char>());

        std::string hash =
            createBlob(content, repo.getObjectsDir());

        if (hash.empty())
        {
            std::cerr << "Error: Could not create blob.\n";
            return;
        }

        index.add(path, hash);
        std::cout << "Added: " << path << "\n";
        std::cout << "Blob hash: " << hash << "\n";
    }
    else if (fs::is_directory(p))
    {
        // Add all files in directory recursively
        for (const auto &entry : fs::recursive_directory_iterator(
                 p,
                 fs::directory_options::skip_permission_denied))
        {
            if (!entry.is_regular_file())
            {
                continue;
            }

            fs::path filePath = entry.path();
            std::string relativePath = filePath.lexically_normal().string();

            // Convert backslashes to forward slashes for consistency
            for (char &c : relativePath)
            {
                if (c == '\\')
                {
                    c = '/';
                }
            }

            // Skip .zerogit and .git directories
            if (relativePath == ".zerogit" ||
                relativePath.rfind(".zerogit/", 0) == 0 ||
                relativePath == ".git" ||
                relativePath.rfind(".git/", 0) == 0)
            {
                continue;
            }

            // Remove leading "./"
            if (relativePath.rfind("./", 0) == 0) {
                relativePath = relativePath.substr(2);
            }

            if (repo.isIgnored(relativePath)) {
                // Silently skip ignored files
                continue;
            }

            std::ifstream file(filePath, std::ios::binary);
            if (!file)
            {
                std::cerr << "Warning: Cannot open file: "
                          << relativePath << "\n";
                continue;
            }

            std::string content(
                (std::istreambuf_iterator<char>(file)),
                std::istreambuf_iterator<char>());

            std::string hash =
                createBlob(content, repo.getObjectsDir());

            if (hash.empty())
            {
                std::cerr << "Warning: Could not create blob for "
                          << relativePath << "\n";
                continue;
            }

            index.add(relativePath, hash);
            std::cout << "Added: " << relativePath << "\n";
        }
    }
    else
    {
        std::cerr << "Error: Path is neither a file nor a directory: "
                  << path << "\n";
        return;
    }
}