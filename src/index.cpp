#include "index.h"
#include <fstream>

Index::Index(
    const std::string &repoPath)
    : repoPath(repoPath)
{
    load();
}

void Index::add(
    const std::string &filePath,
    const std::string &hash)
{
    entries[filePath] = hash;

    save();
}

void Index::remove(
    const std::string &filePath)
{
    entries.erase(filePath);

    save();
}

void Index::clear()
{
    entries.clear();
    save();
}

const std::map<std::string, std::string> &
Index::getEntries() const
{
    return entries;
}

std::string Index::indexPath() const
{
    return repoPath + "/.zerogit/index";
}

void Index::load()
{
    std::ifstream file(indexPath());

    if (!file)
    {
        return;
    }

    std::string filePath;
    std::string hash;

    while (file >> filePath >> hash)
    {
        entries[filePath] = hash;
    }
}

void Index::save()
{
    std::ofstream file(indexPath());

    if (!file)
    {
        return;
    }

    for (const auto &entry : entries)
    {
        file << entry.first
             << " "
             << entry.second
             << "\n";
    }
}

