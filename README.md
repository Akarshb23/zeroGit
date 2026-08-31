# 🚀 ZeroGit — Zero-Dependency Version Control Engine

[![Zero Dependency](https://img.shields.io/badge/Zero%20Dependency-100%25%20Standard%20Library-brightgreen.svg)](#-zero-dependency-manifest--proof)
[![Track A](https://img.shields.io/badge/Hackathon%20Track-Track%20A%3A%20Developer%20Tools%20%26%20CLI-blue.svg)](#-hackathon-track--package-killer)
[![Build Status](https://img.shields.io/badge/Build-Single%20Command-orange.svg)](#-one-command-build)
[![Tests](https://img.shields.io/badge/Tests-12%2F12%20Passing-success.svg)](#-automated-tests)
[![License](https://img.shields.io/badge/License-MIT-purple.svg)](LICENSE)

> A lightweight, zero-dependency Git implementation built from scratch in ISO C++17 for the **Zero Dependency 2026 Hackathon**.

ZeroGit is a complete version-control engine that recreates core Git internals from the ground up: content-addressed object stores, SHA-1 cryptographic hashing, index staging, branch references, parent-linked commit histories, unified diff generation, and safe branch switching.

---

## 🏆 Hackathon Submission Highlights

* **Track:** Track A — Developer Tools & CLI
* **Package Killer Target:** `libgit2` & `Git Core` (Re-implementing a complete VCS from scratch in standard library)
* **STDLIB Log:** [11 Documented Package Substitutions in STDLIB.md](STDLIB.md) (+3 Bonus Target)
* **Zero Runtime Dependencies:** Verified 0 external runtime libraries ([DEPENDENCY_PROOF.md](DEPENDENCY_PROOF.md))
* **Dependency Manifest:** [vcpkg.json](vcpkg.json) (Empty `"dependencies": []`)
* **Automated Tests:** End-to-end integration test suite with 12 passing test cases ([tests/](tests/))
* **Demo Video Guide:** [DEMO_SCRIPT.md](DEMO_SCRIPT.md)

---

## ⚡ One-Command Build

ZeroGit compiles natively across Windows, Linux, and macOS with **zero third-party libraries**.

### Quick One-Liner (Any OS with CMake & C++17 Compiler)
```bash
cmake -B build -S . && cmake --build build --config Release
```

### Or using the build scripts:

#### Windows:
```cmd
.\build.bat
```

#### Linux / macOS:
```bash
chmod +x build.sh && ./build.sh
```

The compiled binary will be located at:
- Windows: `build\zerogit.exe`
- Linux / macOS: `build/zerogit`

---

## 🧪 Automated Tests

Run the automated test suite testing all 12 core commands and edge cases:

#### Windows:
```cmd
tests\run_tests.bat
```

#### Linux / macOS:
```bash
chmod +x tests/run_tests.sh && ./tests/run_tests.sh
```

---

## 📺 5-Minute Demo Video

- **Video Walkthrough & Presentation:** [Demo Video Link / Placeholder](https://github.com/Akarshb23/zeroGit)
- **Detailed Recording Script:** See [DEMO_SCRIPT.md](DEMO_SCRIPT.md) for the timestamped script and exact command sequence.

---

## ✨ Features & Supported Commands

| Command | Description | Zero-Dependency Implementation |
|---|---|---|
| `zerogit init` | Initialize a new repository | Creates `.zerogit/objects`, `refs/heads`, and `HEAD` via `std::filesystem` |
| `zerogit add <file>` | Stage individual file | Serializes content to blob object, computes SHA-1, updates `.zerogit/index` |
| `zerogit add .` | Stage directory recursively | Traverses directory with `fs::recursive_directory_iterator`, filtering `.zerogitignore` |
| `zerogit commit <msg>` | Create a snapshot commit | Creates tree object from index, links parent commit, updates branch ref |
| `zerogit status` | Inspect repository state | Three-way diff between working tree, staging index, and HEAD commit |
| `zerogit log` | View commit history | Traverses parent commit pointers and formats commit messages |
| `zerogit branch [name]` | List or create branches | Inspects and creates branch references under `.zerogit/refs/heads/` |
| `zerogit checkout <branch>` | Switch branches safely | Restores files from commit tree with dirty worktree overwrite protection |
| `zerogit diff` | Inspect unstaged changes | Line-by-line unified diff calculation with colored ANSI terminal output |
| `zerogit show <hash>` | Inspect repository objects | Reads and decodes raw commit, tree, and blob objects from `.zerogit/objects` |
| `zerogit reset` | Unstage changes | Resets the index staging area back to the current HEAD commit |
| `zerogit restore <file>` | Restore working-tree file | Overwrites modified working tree file with staged index content |
| `zerogit rm <file>` | Remove file | Deletes file from working tree and removes entry from index |
| `.zerogitignore` | Ignore file rules | Custom path and pattern matcher ignoring specified files/patterns |

---

## 🧠 How ZeroGit Works

ZeroGit implements Git's content-addressable storage model:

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
                 │ .zerogit/objects│
                 └─────────────────┘
```

1. **Working Tree** — The local files on disk.
2. **Index (`.zerogit/index`)** — Staging area containing `path -> blob_hash` pairs.
3. **Object Store (`.zerogit/objects/ab/cdef...`)** — Content-addressable store holding `blob`, `tree`, and `commit` objects identified by their 40-character SHA-1 hash.

---

## 📦 Basic Usage Tutorial

```bash
# 1. Initialize repository
zerogit init

# 2. Create files
echo "Hello ZeroGit" > test.txt

# 3. Check status
zerogit status

# 4. Stage and commit
zerogit add test.txt
zerogit commit "Initial commit"

# 5. View history
zerogit log

# 6. Create and switch to feature branch
zerogit branch feature
zerogit checkout feature

# 7. Modify and inspect diff
echo "New feature content" >> test.txt
zerogit diff

# 8. Stage all and commit on branch
zerogit add .
zerogit commit "Update test file on feature branch"

# 9. Switch back to main
zerogit checkout main
```

---

## 📁 Repository Structure

```text
zeroGit/
├── .zerogit/                  # Internal repository database
│   ├── objects/               # Content-addressed blobs, trees, commits
│   ├── refs/heads/            # Branch reference pointers
│   ├── HEAD                   # Active symbolic branch pointer
│   └── index                  # Staging area index
├── src/
│   ├── commands/              # CLI subcommands (init, add, commit, status, etc.)
│   ├── blob.cpp               # Blob object construction
│   ├── tree.cpp               # Tree hierarchy indexing
│   ├── commit.cpp             # Commit graph generation
│   ├── hash.cpp / hash.h      # Standalone RFC 3174 SHA-1 implementation
│   ├── index.cpp / index.h    # Staging area index manager
│   ├── repository.cpp / .h    # Repository store & ignore engine
│   └── main.cpp               # CLI dispatcher
├── tests/
│   ├── run_tests.bat          # Automated Windows test runner
│   └── run_tests.sh           # Automated Unix/Linux/macOS test runner
├── CMakeLists.txt             # Minimal zero-dependency build configuration
├── build.bat / build.sh       # One-command build scripts
├── vcpkg.json                 # Empty dependency manifest
├── STDLIB.md                  # Comprehensive standard library substitution log
├── DEPENDENCY_PROOF.md        # Technical zero-dependency audit proof
├── DEMO_SCRIPT.md             # 5-minute video recording script
└── README.md                  # Project documentation
```

---

## 🛡️ Zero-Dependency Manifest & Proof

See [DEPENDENCY_PROOF.md](DEPENDENCY_PROOF.md) for the exhaustive header audit, binary symbol check, and cryptographic verification.

| Metric | Value |
|---|---|
| **External Runtime Dependencies** | `0` |
| **Dependency Manifest (`vcpkg.json`)** | Empty (`"dependencies": []`) |
| **Language Standard** | ISO C++17 |
| **Standard Library Usage** | `<iostream>`, `<filesystem>`, `<fstream>`, `<sstream>`, `<map>`, `<vector>`, `<algorithm>`, `<cstdint>`, `<iomanip>` |

---

## 🤝 Contributing & License

MIT License. See [LICENSE](LICENSE) for details.  
Built for the **Zero Dependency 2026 Hackathon** by Hackathon Raptors.
