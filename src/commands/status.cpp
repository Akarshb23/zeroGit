#include "../hash.h"
#include "../repository.h"
#include "../index.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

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

    Index index(".");

    const auto &entries =
        index.getEntries();

    bool changes = false;

    for (const auto &entry : entries)
    {
        const std::string &filePath =
            entry.first;

        const std::string &expectedHash =
            entry.second;

        std::ifstream file(
            filePath,
            std::ios::binary);

        if (!file)
        {
            std::cout << "deleted: "
                      << filePath
                      << "\n";

            changes = true;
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

        std::string currentHash =
            sha1(blobData);

        if (expectedHash != currentHash)
        {
            std::cout << "modified: "
                      << filePath
                      << "\n";

            changes = true;
        }
    }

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

        if (filePath == ".zerogit" ||
            filePath.rfind(".zerogit/", 0) == 0)
        {
            continue;
        }

        if (filePath == ".git" ||
            filePath.rfind(".git/", 0) == 0)
        {
            continue;
        }

        if (filePath == "build" ||
            filePath.rfind("build/", 0) == 0)
        {
            continue;
        }

        bool tracked = false;

        for (const auto &trackedEntry : entries)
        {
            if (trackedEntry.first == filePath)
            {
                tracked = true;
                break;
            }
        }

        if (!tracked)
        {
            std::cout << "untracked: "
                      << filePath
                      << "\n";

            changes = true;
        }
    }

    if (!changes)
    {
        std::cout
            << "nothing to commit, "
               "working tree clean\n";
    }
}
