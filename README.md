# ZeroGit

> A lightweight Git implementation built from scratch in C++.

ZeroGit is an educational version-control system that recreates core Git concepts from the ground up. The project is designed to explore how Git works internally — from staging and commits to branches, objects, references, and repository state.

It is **not intended to replace Git**. Instead, ZeroGit provides a smaller implementation that makes the underlying concepts easier to understand and experiment with.

---

## ✨ Features

### Repository & Core

* `zerogit init` — Initialize a new repository
* `zerogit add <file>` — Stage a file
* `zerogit add .` — Stage files recursively
* `zerogit commit` — Create a commit from staged changes
* `zerogit status` — Inspect repository state
* `zerogit log` — View commit history

### Branching

* `zerogit branch` — List, create, or delete branches
* `zerogit checkout` — Switch branches or restore files
* Protection against switching branches with conflicting uncommitted changes

### Inspection & Changes

* `zerogit diff` — Inspect changes
* `zerogit show` — Inspect repository objects
* `zerogit rm` — Remove files from the working tree and index
* `zerogit restore` — Restore working-tree files

### Repository Safety

* `zerogit reset` — Reset repository state
* `.zerogitignore` — Ignore files and directories
* Prevent commits when there are no staged changes
* Track staged, unstaged, deleted, and untracked files
* Protect uncommitted work during branch switching

---

## 🧠 How ZeroGit Works

ZeroGit follows the fundamental Git workflow:

```text
                 ┌─────────────────┐
                 │   Working Tree  │
                 │                 │
                 │  Project Files  │
                 └────────┬────────┘
                          │
                       zerogit add
                          │
                          ▼
                 ┌─────────────────┐
                 │      Index      │
                 │                 │
                 │ Staging Area    │
                 └────────┬────────┘
                          │
                    zerogit commit
                          │
                          ▼
                 ┌─────────────────┐
                 │     Commit      │
                 │                 │
                 │    Snapshot     │
                 └────────┬────────┘
                          │
                          ▼
                 ┌─────────────────┐
                 │  Object Store   │
                 │                 │
                 │ Git-style       │
                 │ repository data │
                 └─────────────────┘
```

The three important areas are:

* **Working Tree** — The files currently being edited.
* **Index** — The staging area containing the state that will become the next commit.
* **Object Store** — Persistent repository objects used to represent project history.

This mirrors the fundamental ideas behind Git while keeping the implementation intentionally smaller.

---

## 🛠️ Tech Stack

| Technology             | Purpose               |
| ---------------------- | --------------------- |
| **C++17**              | Core implementation   |
| **CMake**              | Build system          |
| **SHA-1**              | Object identification |
| **File-based storage** | Local repository data |

---

## 🚀 Getting Started

### Prerequisites

You will need:

* A C++17-compatible compiler
* CMake
* Git

### Clone the repository

```bash
git clone https://github.com/akarshb23/zeroGit.git
cd zeroGit
```

### Build

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

After building, make the `zerogit` executable available from your terminal or run it from the generated build directory.

---

## 📦 Basic Usage

Create a new repository:

```bash
zerogit init
```

Create a file:

```bash
echo "Hello ZeroGit" > test.txt
```

Check the repository:

```bash
zerogit status
```

Stage the file:

```bash
zerogit add test.txt
```

Or stage the entire project:

```bash
zerogit add .
```

Create a commit:

```bash
zerogit commit "Initial commit"
```

View the history:

```bash
zerogit log
```

Create a branch:

```bash
zerogit branch feature
```

Switch branches:

```bash
zerogit checkout feature
```

Inspect changes:

```bash
zerogit diff
```

---

## 📁 Repository Structure

A ZeroGit repository contains its own internal repository directory:

```text
project/
├── .zerogit/
│   ├── objects/
│   ├── refs/
│   ├── HEAD
│   └── index
│
├── src/
├── README.md
└── ...
```

The `.zerogit` directory contains the internal data required to maintain repository state and history.

---

## 🔍 Example Workflow

```bash
$ zerogit init
Initialized ZeroGit repository

$ zerogit add test.txt

$ zerogit status
On branch main

Changes to be committed:
    new file: test.txt

$ zerogit commit "Initial commit"
[main abc123] Initial commit

$ zerogit log
commit abc123

    Initial commit
```

After modifying the file:

```bash
$ zerogit status
On branch main

Changes not staged for commit:
    modified: test.txt
```

Stage the change:

```bash
$ zerogit add test.txt
```

Then commit it:

```bash
$ zerogit commit "Update test file"
```

---

## 🗺️ Roadmap

### Current

* [x] Repository initialization
* [x] File staging
* [x] Recursive `add .`
* [x] Commits
* [x] Status tracking
* [x] Commit history
* [x] Branches
* [x] Checkout
* [x] Diff
* [x] Show
* [x] Reset
* [x] Restore
* [x] Remove
* [x] `.zerogitignore`
* [x] Commit safety checks
* [x] Branch switching protection

### Next

* [ ] Merge
* [ ] More robust branch operations
* [ ] Tags
* [ ] Stash
* [ ] Improved error handling
* [ ] Additional Git functionality

### Future

* [ ] Remote repositories
* [ ] `zerogit remote`
* [ ] `zerogit push`
* [ ] `zerogit pull`
* [ ] `zerogit clone`
* [ ] Linux support
* [ ] macOS support
* [ ] GitHub Actions integration

---

## 🎯 Project Goals

ZeroGit is primarily focused on understanding the engineering behind version-control systems.

The project aims to provide practical insight into:

* Repository management
* File tracking
* Staging areas
* Content-addressed storage
* Hash-based object identification
* Commits and snapshots
* References and branches
* Working-tree state
* Change detection
* Version-control workflows

Rather than simply using Git commands, the goal is to understand **what happens when those commands are executed**.

---

## ⚠️ Disclaimer

ZeroGit is an ongoing engineering and educational project.

It is **not a drop-in replacement for Git** and should not be relied upon for production repositories.

For production version control, use Git.

---

## 🤝 Contributing

Contributions, bug reports, testing, documentation improvements, and feature ideas are welcome.

If you find a bug or have an idea for improving ZeroGit:

1. Open an issue.
2. Describe the problem or proposed improvement.
3. Submit a pull request if you have implemented a solution.

---

## 📄 License

See the repository's license file for licensing information.

---

## 🔗 Links

**Repository:**
https://github.com/akarshb23/zeroGit

---

<p align="center">
  <strong>ZeroGit</strong><br>
  Understanding version control by building it.
</p>
