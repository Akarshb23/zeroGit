#include "../repository.h"

#include <iostream>

void statusCommand()
{
    Repository repo(".");

    if (!repo.exists())
    {
        std::cout << "Not a ZeroGit repository.\n";
        return;
    }

    std::cout << "On branch main\n";
    std::cout << "ZeroGit repository is active.\n";
}
