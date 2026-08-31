#include "../repository.h"
#include "../index.h"
#include <cstdio>
#include <iostream>
#include <string>

void rmCommand(
    const std::string &filePath)
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cerr
            << "Not a ZeroGit repository.\n";

        return;
    }

    if (filePath.empty())
    {
        std::cerr
            << "Error: file path cannot be empty.\n";

        return;
    }

    Index index(".");

    const auto &entries =
        index.getEntries();

    auto it =
        entries.find(filePath);

    if (it == entries.end())
    {
        std::cerr
            << "Error: file '"
            << filePath
            << "' is not tracked.\n";

        return;
    }

    if (std::remove(
            filePath.c_str()) != 0)
    {
        std::cerr
            << "Error: could not remove '"
            << filePath
            << "'.\n";

        return;
    }

    index.remove(filePath);

    std::cout
        << "Removed: "
        << filePath
        << "\n";
}

