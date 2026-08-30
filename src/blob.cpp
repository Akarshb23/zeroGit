#include "object.h"

#include <string>

std::string createBlob(const std::string& content) {
Object blob(ObjectType::Blob, content);
return blob.hash();
}
