#include "../hash.h"
#include "../repository.h"
#include "../index.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>

void diffCommand()
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cerr << "Not a ZeroGit repository.\n";
        return;
    }

    Index index(".");

    const auto &entries = index.getEntries();

    bool differences = false;

    for (const auto &entry : entries)
    {
        const std::string &filePath = entry.first;
        const std::string &expectedHash = entry.second;

        std::ifstream file(
            filePath,
            std::ios::binary);

        if (!file)
        {
            std::cout << "diff -- " << filePath << "\n";
            std::cout << "- " << filePath
                      << " (deleted)\n";

            differences = true;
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

        if (currentHash == expectedHash)
        {
            continue;
        }

        differences = true;

        if (expectedHash.length() < 2)
        {
            continue;
        }

        std::string objectPath =
            repo.getObjectsDir() +
            "/" +
            expectedHash.substr(0, 2) +
            "/" +
            expectedHash.substr(2);

        std::ifstream objectFile(
            objectPath,
            std::ios::binary);

        if (!objectFile)
        {
            std::cerr
                << "Warning: old object not found for "
                << filePath
                << "\n";

            continue;
        }

        std::string object(
            (std::istreambuf_iterator<char>(objectFile)),
            std::istreambuf_iterator<char>());

        std::size_t separator =
            object.find('\0');

        std::string oldContent;

        if (separator != std::string::npos)
        {
            oldContent =
                object.substr(separator + 1);
        }

        std::cout
            << "diff -- "
            << filePath
            << "\n";

        std::cout
            << "--- old\n";

        std::cout
            << "+++ new\n";

        std::vector<std::string> oldLines;
        std::vector<std::string> newLines;

        std::string line;

        std::stringstream oldStream(oldContent);

        while (std::getline(oldStream, line))
        {
            oldLines.push_back(line);
        }

        std::stringstream newStream(content);

        while (std::getline(newStream, line))
        {
            newLines.push_back(line);
        }

        std::size_t maxLines =
            std::max(
                oldLines.size(),
                newLines.size());

        for (std::size_t i = 0;
             i < maxLines;
             ++i)
        {
            if (i >= oldLines.size())
            {
                std::cout
                    << "+ "
                    << newLines[i]
                    << "\n";
            }
            else if (i >= newLines.size())
            {
                std::cout
                    << "- "
                    << oldLines[i]
                    << "\n";
            }
            else if (oldLines[i] != newLines[i])
            {
                std::cout
                    << "- "
                    << oldLines[i]
                    << "\n";

                std::cout
                    << "+ "
                    << newLines[i]
                    << "\n";
            }
        }
    }

    if (!differences)
    {
        std::cout
            << "No changes.\n";
    }
}
