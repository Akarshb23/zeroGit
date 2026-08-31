#include "../repository.h"

#include <fstream>
#include <iostream>
#include <string>

std::string readShowObject(
    const std::string &objectsDir,
    const std::string &hash)
{
    if (hash.length() < 2)
    {
        return "";
    }

    std::string filePath =
        objectsDir + "/" +
        hash.substr(0, 2) + "/" +
        hash.substr(2);

    std::ifstream file(
        filePath,
        std::ios::binary);

    if (!file)
    {
        return "";
    }

    return std::string(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>());
}

void showCommand(
    const std::string &hash)
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cerr
            << "Not a ZeroGit repository.\n";
        return;
    }

    if (hash.length() != 40)
    {
        std::cerr
            << "Error: invalid object hash.\n";
        return;
    }

    std::string object =
        readShowObject(
            repo.getObjectsDir(),
            hash);

    if (object.empty())
    {
        std::cerr
            << "Error: object '"
            << hash
            << "' not found.\n";
        return;
    }

    std::size_t separator =
        object.find('\0');

    if (separator == std::string::npos)
    {
        std::cerr
            << "Error: invalid object.\n";
        return;
    }

    std::string header =
        object.substr(0, separator);

    std::string content =
        object.substr(separator + 1);

    std::size_t space =
        header.find(' ');

    std::string type;

    if (space != std::string::npos)
    {
        type =
            header.substr(0, space);
    }

    std::cout
        << "Object: "
        << hash
        << "\n";

    std::cout
        << "Type: "
        << type
        << "\n";

    std::cout
        << "Size: "
        << content.size()
        << "\n\n";

    std::cout
        << content;

    if (!content.empty() &&
        content.back() != '\n')
    {
        std::cout << "\n";
    }
}
