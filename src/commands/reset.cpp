#include "../repository.h"
#include "../index.h"
#include <iostream>
#include <sstream>
#include <map>

void resetCommand()
{
    Repository repo(".");
    if (!repo.exists())
    {
        std::cerr << "Not a ZeroGit repository.\n";
        return;
    }

    std::string headHash = repo.getHeadCommitHash();
    Index index(".");

    if (headHash.empty())
    {
        // No HEAD commit, clear the index
        index.clear();
        std::cout << "Reset index to empty (no HEAD commit).\n";
        return;
    }

    // Load HEAD commit to get tree hash
    std::string commitContent = repo.loadObject(headHash);
    if (commitContent.empty())
    {
        std::cerr << "Error: Could not load HEAD commit.\n";
        return;
    }
    std::string treeHash;
    std::istringstream commitStream(commitContent);
    std::string line;
    while (std::getline(commitStream, line))
    {
        if (line.rfind("tree ", 0) == 0)
        {
            treeHash = line.substr(5);
            break;
        }
    }
    if (treeHash.empty())
    {
        std::cerr << "Error: Could not find tree in HEAD commit.\n";
        return;
    }

    // Load tree object
    std::string treeContent = repo.loadObject(treeHash);
    if (treeContent.empty())
    {
        std::cerr << "Error: Could not load tree object.\n";
        return;
    }

    // Parse tree content to get map of path->hash
    std::map<std::string, std::string> headTree;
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

    // Update index to match headTree
    const auto &currentEntries = index.getEntries();
    for (const auto &[path, hash] : currentEntries)
    {
        index.remove(path);
    }
    for (const auto &[path, hash] : headTree)
    {
        index.add(path, hash);
    }

    std::cout << "Reset index to HEAD commit.\n";
}