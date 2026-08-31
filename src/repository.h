#pragma once
#include <string>
#include <vector>

class Repository {
public:
explicit Repository(const std::string& path = ".");


void init();

bool exists() const;

std::string getGitDir() const;
std::string getObjectsDir() const;

/**
 * Loads the content of an object given its hash.
 * Returns the content (without the object header) as a string,
 * or empty string if the object does not exist or cannot be read.
 */
std::string loadObject(const std::string& hash) const;

/**
 * Returns the hash of the HEAD commit, or empty string if HEAD cannot be resolved.
 */
std::string getHeadCommitHash() const;

/**
 * Returns true if the given path should be ignored according to .zerogitignore.
 */
bool isIgnored(const std::string& path) const;

private:
std::string path;
mutable bool ignorePatternsLoaded = false;
mutable std::vector<std::string> ignorePatterns;

void loadIgnorePatterns() const;
};
