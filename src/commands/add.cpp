#include "../repository.h"
#include "../index.h"
#include <fstream>
#include <iostream>
#include <string>

std::string createBlob(
    const std::string &content,
    const std::string &objectsDir);

void addCommand(const std::string &filePath)
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cerr << "Not a ZeroGit repository.\n";
        return;
    }

    std::ifstream file(filePath, std::ios::binary);

    if (!file)
    {
        std::cerr << "Error: Cannot open file: "
                  << filePath << "\n";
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

    Index index(".");
    index.add(filePath, hash);

    std::cout << "Added: " << filePath << "\n";
    std::cout << "Blob hash: " << hash << "\n";
}
