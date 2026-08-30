#include "../repository.h"
#include "../hash.h"
#include <fstream>
#include <iostream>
#include <string>

void addCommand(const std::string &filePath)
{
    std::ifstream file(filePath, std::ios::binary);

    if (!file)
    {
        std::cerr << "Error: Cannot open file: "
                  << filePath << "\n";
        return;
    }

    std::string content(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>());

    std::string hash = sha1(content);

    std::cout << "Added: " << filePath << "\n";
    std::cout << "Blob hash: " << hash << "\n";
}
