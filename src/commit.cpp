#include "object.h"
#include <string>
std::string createCommit(
const std::string& treeHash,
const std::string& parentHash,
const std::string& message
) {
std::string content;


content += "tree " + treeHash + "\n";

if (!parentHash.empty()) {
    content += "parent " + parentHash + "\n";
}

content += "\n";
content += message;
content += "\n";

Object commit(ObjectType::Commit, content);

return commit.hash();


}
