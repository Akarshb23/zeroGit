#include "../hash.h"
#include "../repository.h"
#include "../index.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>

namespace fs = std::filesystem;

void statusCommand()
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cerr << "Not a ZeroGit repository.\n";
        return;
    }

    std::string branch = "main";

    std::ifstream headFile(
        repo.getGitDir() + "/HEAD");

    if (headFile)
    {
        std::string head;
        std::getline(headFile, head);

        const std::string prefix =
            "ref: refs/heads/";

        if (head.rfind(prefix, 0) == 0)
        {
            branch = head.substr(prefix.length());
        }
    }

    std::cout << "On branch "
              << branch
              << "\n";

    // Get HEAD commit hash
    std::string headHash = repo.getHeadCommitHash();
    bool hasHead = !headHash.empty();

    // Load HEAD tree if exists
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

    // Load index
    Index index(".");
    const auto &indexEntries = index.getEntries();

    // Walk working tree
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

    // Compute changes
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

    // Changes not staged for commit: index vs working tree
    std::vector<std::string> modifiedNotStaged; // modified in working tree but not staged
    std::vector<std::string> deletedNotStaged;  // deleted in working tree but not staged
    std::vector<std::string> addedNotStaged;    // new files in working tree not in index (untracked)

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

    // Untracked files: in workTree but not in index
    for (const auto &[path, hash] : workTree)
    {
        if (indexEntries.find(path) == indexEntries.end())
        {
            addedNotStaged.push_back(path);
        }
    }

    // Filter out ignored files from untracked
    std::vector<std::string> filteredAddedNotStaged;
    for (const std::string& path : addedNotStaged)
    {
        if (!repo.isIgnored(path))
        {
            filteredAddedNotStaged.push_back(path);
        }
    }

    // Output
    bool anyChanges = false;

    if (!addedToIndex.empty() || !modifiedInIndex.empty() || !deletedFromIndex.empty())
    {
        anyChanges = true;
        std::cout << "\nChanges to be committed:\n";
        std::cout << "  (use \"zerogit restore --staged <file>...\" to unstage)\n";
        for (const auto &path : addedToIndex)
        {
            std::cout << "        new file:   " << path << "\n";
        }
        for (const auto &path : modifiedInIndex)
        {
            std::cout << "        modified:   " << path << "\n";
        }
        for (const auto &path : deletedFromIndex)
        {
            std::cout << "        deleted:    " << path << "\n";
        }
    }

    if (!modifiedNotStaged.empty() || !deletedNotStaged.empty())
    {
        anyChanges = true;
        std::cout << "\nChanges not staged for commit:\n";
        std::cout << "  (use \"zerogit add <file>...\" to update what will be committed)\n";
        std::cout << "  (use \"zerogit restore <file>...\" to discard changes in working directory)\n";
        for (const auto &path : modifiedNotStaged)
        {
            std::cout << "        modified:   " << path << "\n";
        }
        for (const auto &path : deletedNotStaged)
        {
            std::cout << "        deleted:    " << path << "\n";
        }
    }

    if (!filteredAddedNotStaged.empty())
    {
        anyChanges = true;
        std::cout << "\nUntracked files:\n";
        std::cout << "  (use \"zerogit add <file>...\" to include in what will be committed)\n";
        for (const auto &path : filteredAddedNotStaged)
        {
            std::cout << "        " << path << "\n";
        }
    }

    if (!anyChanges)
    {
        std::cout << "\nnothing to commit, working tree clean\n";
    }
}