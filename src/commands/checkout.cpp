#include "../repository.h"
#include "../index.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

std::string readObject(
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

std::string getObjectContent(
    const std::string &object)
{
    std::size_t separator =
        object.find('\0');

    if (separator == std::string::npos)
    {
        return "";
    }

    return object.substr(separator + 1);
}

void checkoutCommand(
    const std::string &branch)
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cerr << "Not a ZeroGit repository.\n";
        return;
    }

    std::string refPath =
        repo.getGitDir() +
        "/refs/heads/" +
        branch;

    std::ifstream refFile(refPath);

    if (!refFile)
    {
        std::cerr << "Error: branch '"
                  << branch
                  << "' does not exist.\n";
        return;
    }

    std::string commitHash;

    std::getline(
        refFile,
        commitHash);

    if (commitHash.empty())
    {
        std::cerr << "Error: branch has no commits.\n";
        return;
    }

    std::string commitObject =
        readObject(
            repo.getObjectsDir(),
            commitHash);

    if (commitObject.empty())
    {
        std::cerr << "Error: commit object not found.\n";
        return;
    }

    std::string commitContent =
        getObjectContent(commitObject);

    std::string treeHash;

    std::stringstream commitStream(
        commitContent);

    std::string line;

    while (std::getline(
        commitStream,
        line))
    {
        if (line.rfind("tree ", 0) == 0)
        {
            treeHash = line.substr(5);
            break;
        }
    }

    if (treeHash.empty())
    {
        std::cerr << "Error: tree not found in commit.\n";
        return;
    }

    std::string treeObject =
        readObject(
            repo.getObjectsDir(),
            treeHash);

    if (treeObject.empty())
    {
        std::cerr << "Error: tree object not found.\n";
        return;
    }

    std::string treeContent =
        getObjectContent(treeObject);

    std::stringstream treeStream(
        treeContent);

    Index index(".");

    while (std::getline(
        treeStream,
        line))
    {
        if (line.empty())
        {
            continue;
        }

        std::stringstream entry(line);

        std::string type;
        std::string blobHash;
        std::string filePath;

        entry >> type >> blobHash >> filePath;

        if (type != "blob" ||
            blobHash.empty() ||
            filePath.empty())
        {
            continue;
        }

        std::string blobObject =
            readObject(
                repo.getObjectsDir(),
                blobHash);

        if (blobObject.empty())
        {
            std::cerr << "Warning: blob not found for "
                      << filePath
                      << "\n";
            continue;
        }

        std::string content =
            getObjectContent(blobObject);

        std::ofstream file(
            filePath,
            std::ios::binary);

        if (!file)
        {
            std::cerr << "Error: cannot restore "
                      << filePath
                      << "\n";
            continue;
        }

        file.write(
            content.data(),
            static_cast<std::streamsize>(
                content.size()));

        file.close();

        index.add(
            filePath,
            blobHash);
    }

    std::ofstream headFile(
        repo.getGitDir() + "/HEAD");

    if (!headFile)
    {
        std::cerr << "Error: cannot update HEAD.\n";
        return;
    }

    headFile << "ref: refs/heads/"
             << branch
             << "\n";

    std::cout << "Switched to branch '"
              << branch
              << "'.\n";
}
