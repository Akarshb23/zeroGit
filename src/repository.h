#pragma once

#include <string>

class Repository {
public:
explicit Repository(const std::string& path = ".");


void init();

bool exists() const;

std::string getGitDir() const;
std::string getObjectsDir() const;


private:
std::string path;
};
