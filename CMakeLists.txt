cmake_minimum_required(VERSION 3.15)
project(ZeroGit)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(zerogit
    src/main.cpp

    src/hash.cpp
    src/object.cpp
    src/blob.cpp
    src/repository.cpp
    src/index.cpp
    src/tree.cpp
    src/refs.cpp
    src/commit.cpp
    src/commands/init.cpp
    src/commands/add.cpp
    src/commands/commit.cpp
    src/commands/status.cpp
    src/commands/log.cpp
    src/commands/branch.cpp
    src/commands/checkout.cpp
    src/commands/show.cpp
    src/commands/diff.cpp
    src/commands/rm.cpp
    src/commands/restore.cpp
    src/commands/reset.cpp
)

