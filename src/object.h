#pragma once

#include <string>

enum class ObjectType {
Blob,
Tree,
Commit
};

class Object {
public:
Object(ObjectType type, const std::string& content);


ObjectType getType() const;
const std::string& getContent() const;

std::string serialize() const;
std::string hash() const;


private:
ObjectType type;
std::string content;
};
