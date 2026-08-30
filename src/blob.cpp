#include "object.h"
#include "hash.h"
#include <fstream>
#include <string>

std::string createBlob(
    const std::string &content,
    const std::string &objectsDir)
{
    Object blob(ObjectType::Blob, content);

    std::string hash = blob.hash();

    if (hash.length() < 2)
    {
        return "";
    }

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
        std::ofstream file(filePath, std::ios::binary);

        if (!file)
        {
            return "";
        }

        file << blob.serialize();
    }

    return hash;
}
