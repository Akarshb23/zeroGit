#include <iostream>
#include <string>

void initCommand();

void addCommand(
    const std::string &filePath);

void commitCommand(
    const std::string &message);

void statusCommand();

void logCommand();

void branchCommand(
    const std::string &branch);

void checkoutCommand(
    const std::string &branch);

void showCommand(
    const std::string &hash);

void diffCommand();

void rmCommand(
    const std::string &filePath);

void restoreCommand(
    const std::string &filePath);

void resetCommand();

int main(
    int argc,
    char *argv[])
{
    if (argc < 2)
    {
        std::cout
            << "ZeroGit - A lightweight Git implementation\n\n";

        std::cout << "Usage:\n";
        std::cout << "  zerogit init\n";
        std::cout << "  zerogit add <file>\n";
        std::cout << "  zerogit commit <message>\n";
        std::cout << "  zerogit status\n";
        std::cout << "  zerogit log\n";
        std::cout << "  zerogit branch [branch]\n";
        std::cout << "  zerogit checkout <branch>\n";
        std::cout << "  zerogit show <hash>\n";
        std::cout << "  zerogit diff\n";
        std::cout << "  zerogit rm <file>\n";
        std::cout << "  zerogit restore <file>\n";

        return 0;
    }

    std::string command =
        argv[1];

    if (command == "init")
    {
        initCommand();
    }
    else if (command == "add")
    {
        if (argc < 3)
        {
            std::cerr
                << "Usage: zerogit add <file>\n";

            return 1;
        }

        addCommand(argv[2]);
    }
    else if (command == "commit")
    {
        if (argc < 3)
        {
            std::cerr
                << "Usage: zerogit commit <message>\n";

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
        if (argc >= 3)
        {
            branchCommand(argv[2]);
        }
        else
        {
            branchCommand("");
        }
    }
    else if (command == "checkout")
    {
        if (argc < 3)
        {
            std::cerr
                << "Usage: zerogit checkout <branch>\n";

            return 1;
        }

        checkoutCommand(argv[2]);
    }
    else if (command == "show")
    {
        if (argc < 3)
        {
            std::cerr
                << "Usage: zerogit show <hash>\n";

            return 1;
        }

        showCommand(argv[2]);
    }
    else if (command == "diff")
    {
        diffCommand();
    }
    else if (command == "rm")
    {
        if (argc < 3)
        {
            std::cerr
                << "Usage: zerogit rm <file>\n";

            return 1;
        }

        rmCommand(argv[2]);
    }
    else if (command == "restore")
    {
        if (argc < 3)
        {
            std::cerr
                << "Usage: zerogit restore <file>\n";

            return 1;
        }

        restoreCommand(argv[2]);
    }
    else if (command == "reset")
    {
        resetCommand();
    }
    else
    {
        std::cerr
            << "Unknown command: "
            << command
            << "\n";

        return 1;
    }

    return 0;
}

