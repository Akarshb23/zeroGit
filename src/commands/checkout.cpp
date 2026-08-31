#include "../repository.h"
#include "../index.h"
#include "../hash.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <map>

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

    // Safety check: refuse to checkout if there are uncommitted changes
    // that would be overwritten.
    // We'll check for any staged changes (index vs HEAD) or any changes not staged
    // (working tree vs index).
    std::string headHash = repo.getHeadCommitHash();
    bool hasHead = !headHash.empty();

    std::map<std::string, std::string> headTree; // path -> hash
    if (hasHead)
    {
        std::string commitContent = repo.loadObject(headHash);
        if (!commitContent.empty())
        {
            // Parse commit to get tree hash
            std::istringstream commitStream(commitContent);
            std::string line;
            std::string treeHash;
            while (std::getline(commitStream, line))
            {
                if (line.rfind("tree ", 0) == 0)
                {
                    treeHash = line.substr(5);
                    break;
                }
            }
            if (!treeHash.empty())
            {
                std::string treeContent = repo.loadObject(treeHash);
                if (!treeContent.empty())
                {
                    // Parse tree content: each line "blob <hash> <path>"
                    std::istringstream treeStream(treeContent);
                    std::string treeLine;
                    while (std::getline(treeStream, treeLine))
                    {
                        if (treeLine.empty()) continue;
                        std::istringstream lineStream(treeLine);
                        std::string type, hash, path;
                        lineStream >> type >> hash >> path;
                        if (type == "blob" && !hash.empty() && !path.empty())
                        {
                            headTree[path] = hash;
                        }
                    }
                }
            }
        }
    }

    Index index(".");
    const auto &indexEntries = index.getEntries();

    // Compute staged changes (index vs HEAD)
    std::vector<std::string> addedToIndex;   // staged new files
    std::vector<std::string> modifiedInIndex; // staged modified files
    std::vector<std::string> deletedFromIndex; // staged deletions

    if (hasHead)
    {
        // Compare HEAD tree to index
        for (const auto &[path, hash] : headTree)
        {
            auto it = indexEntries.find(path);
            if (it == indexEntries.end())
            {
                // File in HEAD but not in index => deleted from index (staged deletion)
                deletedFromIndex.push_back(path);
            }
            else if (it->second != hash)
            {
                // File exists in both but hash differs => modified in index (staged modification)
                modifiedInIndex.push_back(path);
            }
        }
        for (const auto &[path, hash] : indexEntries)
        {
            auto it = headTree.find(path);
            if (it == headTree.end())
            {
                // File in index but not in HEAD => added to index (staged new file)
                addedToIndex.push_back(path);
            }
        }
    }
    else
    {
        // No HEAD commit, everything in index is staged new
        for (const auto &[path, hash] : indexEntries)
        {
            addedToIndex.push_back(path);
        }
    }

    // Compute workTree (current working directory)
    namespace fs = std::filesystem;
    std::map<std::string, std::string> workTree; // path -> hash
    for (const auto &entry :
         fs::recursive_directory_iterator(
             ".",
             fs::directory_options::skip_permission_denied))
    {
        if (!entry.is_regular_file())
        {
            continue;
        }

        fs::path path = entry.path();
        std::string filePath =
            path.lexically_relative(".").string();

        for (char &c : filePath)
        {
            if (c == '\\')
            {
                c = '/';
            }
        }

        // Skip .zerogit and .git directories
        if (filePath == ".zerogit" ||
            filePath.rfind(".zerogit/", 0) == 0 ||
            filePath == ".git" ||
            filePath.rfind(".git/", 0) == 0)
        {
            continue;
        }

        // Compute hash of file
        std::ifstream file(filePath, std::ios::binary);
        if (!file)
        {
            continue;
        }
        std::string content(
            (std::istreambuf_iterator<char>(file)),
            std::istreambuf_iterator<char>());
        std::string blobData =
            "blob " +
            std::to_string(content.size()) +
            std::string(1, '\0') +
            content;
        std::string hash = sha1(blobData);
        workTree[filePath] = hash;
    }

    // Compute changes not staged for commit (index vs working tree)
    std::vector<std::string> modifiedNotStaged; // modified in working tree but not staged
    std::vector<std::string> deletedNotStaged;  // deleted in working tree but not staged
    // Note: addedNotStaged (untracked) we ignore for safety because they are safe to lose?
    // We'll consider them safe for now.

    for (const auto &[path, hash] : indexEntries)
    {
        auto it = workTree.find(path);
        if (it == workTree.end())
        {
            // File in index but missing in working tree => deleted not staged
            deletedNotStaged.push_back(path);
        }
        else if (it->second != hash)
        {
            // File exists in both but hash differs => modified not staged
            modifiedNotStaged.push_back(path);
        }
    }

    // If there are any staged changes or any changes not staged, refuse to checkout.
    bool hasChanges = !(addedToIndex.empty() && modifiedInIndex.empty() && deletedFromIndex.empty()
                        && modifiedNotStaged.empty() && deletedNotStaged.empty());

    if (hasChanges)
    {
        std::cerr << "Error: Your local changes to the following files would be overwritten by checkout:\n";
        // We could list the files, but for simplicity we just give a generic message.
        std::cerr << "Please commit or stash your changes before switching branches.\n";
        return;
    }

    // If we are checking out the same branch, we can allow it (though it's a no-op).
    // We'll still proceed.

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

    index.clear();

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
