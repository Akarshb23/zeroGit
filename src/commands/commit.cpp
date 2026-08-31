#include "../repository.h"
#include "../index.h"
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <sstream>

std::string createTree(
    const std::map<std::string, std::string> &entries,
    const std::string &objectsDir);

std::string createCommit(
    const std::string &treeHash,
    const std::string &parentHash,
    const std::string &message,
    const std::string &objectsDir);

std::string getCurrentBranch(
    const std::string &gitDir)
{
    std::ifstream headFile(
        gitDir + "/HEAD");

    if (!headFile)
    {
        return "main";
    }

    std::string head;
    std::getline(headFile, head);

    const std::string prefix = "ref: refs/heads/";

    if (head.find(prefix) == 0)
    {
        return head.substr(prefix.length());
    }

    return "main";
}

std::string getParentCommit(
    const std::string &gitDir,
    const std::string &branch)
{
    std::ifstream refFile(
        gitDir + "/refs/heads/" + branch);

    if (!refFile)
    {
        return "";
    }

    std::string hash;
    std::getline(refFile, hash);

    return hash;
}

void commitCommand(
    const std::string &message)
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cerr << "Not a ZeroGit repository.\n";
        return;
    }

    // Determine if there are any staged changes relative to HEAD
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

    if (addedToIndex.empty() && modifiedInIndex.empty() && deletedFromIndex.empty())
    {
        std::cerr << "nothing to commit, working tree clean\n";
        return;
    }

    // Proceed to create commit from the current index (staged changes)
    std::string treeHash =
        createTree(
            indexEntries,
            repo.getObjectsDir());

    if (treeHash.empty())
    {
        std::cerr << "Error: Could not create tree.\n";
        return;
    }

    std::string branch =
        getCurrentBranch(
            repo.getGitDir());

    std::string parentHash =
        getParentCommit(
            repo.getGitDir(),
            branch);

    std::string commitHash =
        createCommit(
            treeHash,
            parentHash,
            message,
            repo.getObjectsDir());

    if (commitHash.empty())
    {
        std::cerr << "Error: Could not create commit.\n";
        return;
    }

    std::ofstream refFile(
        repo.getGitDir() +
        "/refs/heads/" +
        branch);

    if (!refFile)
    {
        std::cerr << "Error: Could not update branch.\n";
        return;
    }

    refFile << commitHash << "\n";

    std::cout << "[" << branch << " "
              << commitHash << "] "
              << message << "\n";
}
