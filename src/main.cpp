#include <iostream>
#include <string>

void initCommand();
void addCommand(const std::string &filePath);
void commitCommand(const std::string &message);
void statusCommand();
void logCommand();
void checkoutCommand(const std::string &branch);
void branchCommand(const std::string &branch);

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cout << "ZeroGit - A lightweight Git implementation\n\n";

        std::cout << "Usage:\n";
        std::cout << "  zerogit init\n";
        std::cout << "  zerogit add <file>\n";
        std::cout << "  zerogit commit <message>\n";
        std::cout << "  zerogit status\n";
        std::cout << "  zerogit log\n";
        std::cout << "  zerogit branch <branch>\n";
        std::cout << "  zerogit checkout <branch>\n";

        return 0;
    }

    std::string command = argv[1];

    if (command == "init")
    {
        initCommand();
    }
    else if (command == "add")
    {
        if (argc < 3)
        {
            std::cerr << "Usage: zerogit add <file>\n";
            return 1;
        }

        addCommand(argv[2]);
    }
    else if (command == "commit")
    {
        if (argc < 3)
        {
            std::cerr << "Usage: zerogit commit <message>\n";
            return 1;
        }

        commitCommand(argv[2]);
    }
    else if (command == "status")
    {
        statusCommand();
    }
    else if (command == "log")
    {
        logCommand();
    }
    else if (command == "branch")
    {
        if (argc < 3)
        {
            std::cerr << "Usage: zerogit branch <branch>\n";
            return 1;
        }

        branchCommand(argv[2]);
    }
    else if (command == "checkout")
    {
        if (argc < 3)
        {
            std::cerr << "Usage: zerogit checkout <branch>\n";
            return 1;
        }

        checkoutCommand(argv[2]);
    }
    else
    {
        std::cerr << "Unknown command: " << command << "\n";
        return 1;
    }

    return 0;
}
