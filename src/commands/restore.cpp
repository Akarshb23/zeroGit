#include "../repository.h"
#include "../index.h"

#include <fstream>
#include <iostream>
#include <string>

void restoreCommand(const std::string &filePath)
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cerr << "Not a ZeroGit repository.\n";
        return;
    }

    if (filePath.empty())
    {
        std::cerr << "Error: file path cannot be empty.\n";
        return;
    }

    Index index(".");

    const auto &entries = index.getEntries();

    auto it = entries.find(filePath);

    if (it == entries.end())
    {
        std::cerr
            << "Error: file '"
            << filePath
            << "' is not tracked.\n";

        return;
    }

    const std::string &hash = it->second;

    if (hash.length() < 2)
    {
        std::cerr << "Error: invalid object hash.\n";
        return;
    }

    std::string objectPath =
        repo.getObjectsDir() +
        "/" +
        hash.substr(0, 2) +
        "/" +
        hash.substr(2);

    std::ifstream objectFile(
        objectPath,
        std::ios::binary);

    if (!objectFile)
    {
        std::cerr
            << "Error: object not found for "
            << filePath
            << "\n";

        return;
    }

    std::string object(
        (std::istreambuf_iterator<char>(objectFile)),
        std::istreambuf_iterator<char>());

    std::size_t separator = object.find('\0');

    if (separator == std::string::npos)
    {
        std::cerr << "Error: invalid blob object.\n";
        return;
    }

    std::string content =
        object.substr(separator + 1);

    std::ofstream file(
        filePath,
        std::ios::binary);

    if (!file)
    {
        std::cerr
            << "Error: could not restore '"
            << filePath
            << "'.\n";

        return;
    }

    file.write(
        content.data(),
        static_cast<std::streamsize>(content.size()));

    file.close();

    std::cout
        << "Restored: "
        << filePath
        << "\n";
}