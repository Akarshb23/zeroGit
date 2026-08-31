#pragma once
#include <map>
#include <string>

class Index
{
public:
    explicit Index(
        const std::string &repoPath = ".");

    void add(
        const std::string &filePath,
        const std::string &hash);

    void remove(
        const std::string &filePath);

    const std::map<std::string, std::string> &
    getEntries() const;

private:
    std::string repoPath;

    std::map<std::string, std::string> entries;

    std::string indexPath() const;

    void load();
    void save();
};

