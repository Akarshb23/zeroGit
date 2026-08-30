#include "hash.h"
#include <filesystem>
#include <fstream>
#include <map>
#include <string>

namespace fs = std::filesystem;

class Index {
public:
explicit Index(const std::string& repoPath = ".")
: repoPath(repoPath) {
}


void add(const std::string& filePath) {
    std::ifstream file(filePath, std::ios::binary);

    if (!file) {
        return;
    }

    std::string content(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>()
    );

    std::string hash = sha1(content);

    entries[filePath] = hash;
}

const std::map<std::string, std::string>& getEntries() const {
    return entries;
}


private:
std::string repoPath;
std::map<std::string, std::string> entries;
};
