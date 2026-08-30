#include "repository.h"
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace fs = std::filesystem;

Repository::Repository(const std::string& path)
: path(path) {
}

bool Repository::exists() const {
return fs::exists(fs::path(path) / ".zerogit");
}

std::string Repository::getGitDir() const {
return (fs::path(path) / ".zerogit").string();
}

std::string Repository::getObjectsDir() const {
return (fs::path(path) / ".zerogit" / "objects").string();
}

void Repository::init() {
fs::path gitDir = fs::path(path) / ".zerogit";
fs::path objectsDir = gitDir / "objects";
fs::path refsDir = gitDir / "refs";
fs::path headsDir = refsDir / "heads";


if (fs::exists(gitDir)) {
    throw std::runtime_error("Repository already exists");
}

fs::create_directories(objectsDir);
fs::create_directories(headsDir);

std::ofstream headFile(gitDir / "HEAD");
headFile << "ref: refs/heads/main\n";
headFile.close();


}
