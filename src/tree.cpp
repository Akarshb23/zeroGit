#include "hash.h"
#include <map>
#include <sstream>
#include <string>

struct TreeEntry {
std::string name;
std::string hash;
};

std::string createTree(const std::map<std::string, std::string>& entries) {
std::stringstream content;


for (const auto& entry : entries) {
    content << entry.first
            << " "
            << entry.second
            << "\n";
}

return sha1(content.str());


}
