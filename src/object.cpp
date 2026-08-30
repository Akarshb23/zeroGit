#include "object.h"
#include "hash.h"

Object::Object(ObjectType type, const std::string& content)
: type(type), content(content) {
}

ObjectType Object::getType() const {
return type;
}

const std::string& Object::getContent() const {
return content;
}

std::string Object::serialize() const {
std::string typeName;


switch (type) {
    case ObjectType::Blob:
        typeName = "blob";
        break;

    case ObjectType::Tree:
        typeName = "tree";
        break;

    case ObjectType::Commit:
        typeName = "commit";
        break;
}

return typeName + " " +
       std::to_string(content.size()) +
       '\0' +
       content;


}

std::string Object::hash() const {
return sha1(serialize());
}
