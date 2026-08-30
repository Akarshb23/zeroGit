#include "object.h"
#include <fstream>
#include <map>
#include <sstream>
#include <string>

std::string createTree(
    const std::map<std::string, std::string> &entries,
    const std::string &objectsDir)
{
    std::stringstream content;

    for (const auto &entry : entries)
    {
        content << "blob "
                << entry.second
                << " "
                << entry.first
                << "\n";
    }

    Object tree(ObjectType::Tree, content.str());

    std::string hash = tree.hash();

    std::string directory =
        objectsDir + "/" + hash.substr(0, 2);

    std::string filePath =
        directory + "/" + hash.substr(2);

    std::string command =
        "mkdir \"" + directory + "\" 2>nul";

    system(command.c_str());

    std::ifstream existing(filePath);

    if (!existing.good())
    {
        std::ofstream file(
            filePath,
            std::ios::binary);

        if (!file)
        {
            return "";
        }

        file << tree.serialize();
    }

    return hash;
}
