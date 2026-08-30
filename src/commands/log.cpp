#include "../repository.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

std::string readCommitObject(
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

void logCommand()
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cout << "Not a ZeroGit repository.\n";
        return;
    }

    std::ifstream headFile(
        repo.getGitDir() + "/HEAD");

    if (!headFile)
    {
        std::cout << "No commits yet.\n";
        return;
    }

    std::string head;
    std::getline(headFile, head);

    if (head.rfind("ref: ", 0) != 0)
    {
        std::cout << "No commits yet.\n";
        return;
    }

    std::string refPath =
        repo.getGitDir() + "/" +
        head.substr(5);

    std::ifstream refFile(refPath);

    if (!refFile)
    {
        std::cout << "No commits yet.\n";
        return;
    }

    std::string commitHash;
    std::getline(refFile, commitHash);

    if (commitHash.empty())
    {
        std::cout << "No commits yet.\n";
        return;
    }

    while (!commitHash.empty())
    {
        std::string object =
            readCommitObject(
                repo.getObjectsDir(),
                commitHash);

        if (object.empty())
        {
            break;
        }

        std::stringstream stream(object);

        std::string line;
        std::string parentHash;
        std::string message;

        bool messageStarted = false;

        while (std::getline(stream, line))
        {
            if (line.rfind("parent ", 0) == 0)
            {
                parentHash = line.substr(7);
            }
            else if (line.empty())
            {
                messageStarted = true;
            }
            else if (messageStarted)
            {
                if (!message.empty())
                {
                    message += "\n";
                }

                message += line;
            }
        }

        std::cout << "commit "
                  << commitHash
                  << "\n";

        if (!message.empty())
        {
            std::cout << "    "
                      << message
                      << "\n";
        }

        if (parentHash.empty())
        {
            break;
        }

        commitHash = parentHash;

        std::cout << "\n";
    }
}
