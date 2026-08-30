#include "../repository.h"

#include <iostream>

void initCommand() {
try {
Repository repo(".");
repo.init();


    std::cout << "Initialized empty ZeroGit repository.\n";
}
catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << "\n";
}


}
