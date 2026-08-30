#include "object.h"
#include <fstream>
#include <string>

std::string createCommit(
    const std::string &treeHash,
    const std::string &parentHash,
    const std::string &message,
    const std::string &objectsDir)
{
    std::string content;

    content += "tree " + treeHash + "\n";

    if (!parentHash.empty())
    {
        content += "parent " + parentHash + "\n";
    }

    content += "\n";
    content += message;
    content += "\n";

    Object commit(
        ObjectType::Commit,
        content);

    std::string hash = commit.hash();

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

        file << commit.serialize();
    }

    return hash;
}
