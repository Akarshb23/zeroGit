# 📚 STDLIB.md — Standard Library Replacements & Architecture

> **Hackathon:** Zero Dependency 2026 (Hackathon Raptors)  
> **Track:** Track A — Developer Tools & CLI  
> **Package Killer Submission:** `libgit2` & `Git Core` (Re-implementing a complete VCS from scratch)  
> **STDLIB Log Count:** 11 Documented Package Substitutions (+3 Bonus Target)

---

## 🎯 Overview & Philosophy

In modern software development, building a version control CLI or Git tool almost inevitably involves pulling in heavy third-party packages: `libgit2` for repository state and object storage, `OpenSSL` for cryptographic SHA-1 hashes, `boost::filesystem` for directory traversals, `CLI11` for command dispatching, `diffutils / libxdiff` for file comparison, and `nlohmann/json` for metadata serialization.

**ZeroGit was built under strict Zero-Dependency constraints using only the ISO C++17 Standard Library.**

Below is the exhaustive documentation of the packages that would normally be used and how they were replaced with standard library facilities and first-principles algorithms.

---

## 📊 Substitution Matrix (STDLIB Log: 11 Substitutions)

| # | Package Normally Used | Replaced By (C++ Standard Library) | Primary Files |
|---|---|---|---|
| 1 | **`libgit2` / Git Core** | Custom Object Store & Ref Graph | `src/repository.cpp`, `src/commit.cpp`, `src/tree.cpp` |
| 2 | **`OpenSSL / libcrypto`** | Standalone RFC 3174 SHA-1 with `<cstdint>`, `<iomanip>` | `src/hash.cpp`, `src/hash.h` |
| 3 | **`boost::filesystem` / `dirent`** | `std::filesystem` (C++17) | `src/repository.cpp`, `src/commands/add.cpp` |
| 4 | **`CLI11` / `cxxopts` / `getopt`** | Standard CLI dispatcher with `argc`, `argv`, `std::string` | `src/main.cpp` |
| 5 | **`diffutils` / `libxdiff`** | Line-by-line unified diff generator (`<vector>`, `<sstream>`) | `src/commands/diff.cpp` |
| 6 | **`sqlite3` / `leveldb` / `lmdb`** | In-Memory `std::map<string, string>` index + TSV file stream | `src/index.cpp`, `src/index.h` |
| 7 | **`nlohmann/json` / `protobuf`** | Git object format serialization (`std::stringstream`, `\0` null-byte delimitation) | `src/object.cpp`, `src/tree.cpp` |
| 8 | **`fnmatch` / `glob` / `gitignore`** | Custom pattern engine (`std::string::find`, `std::replace`) | `src/repository.cpp` (`isIgnored`) |
| 9 | **`fmtlib` / `spdlog`** | Standard streams formatting (`std::cout`, `std::cerr`, `<iomanip>`) | `src/commands/*.cpp` |
| 10 | **`colorama` / `rang` / `ncurses`** | Native ANSI VT100 Terminal Escape Sequences | `src/commands/status.cpp`, `src/commands/diff.cpp` |
| 11 | **`boost::algorithm::string`** | Standard algorithm compositions (`std::replace`, `find_first_not_of`, `substr`) | `src/repository.cpp`, `src/commands/checkout.cpp` |

---

## 🔬 Detailed Substitution Deep-Dives

### 1. `libgit2` $\rightarrow$ Custom Content-Addressable Storage (CAS)
* **Normally:** Developers link `libgit2` (~30,000 lines of C) or shell out to `/usr/bin/git` to manipulate Git repositories, create commits, build trees, and inspect branches.
* **Instead:** ZeroGit implements Git's content-addressable storage engine directly in C++17.
* **How it Works:** 
  - Every file is wrapped into a Git object format: `<type> <size>\0<content>`.
  - The object's SHA-1 hash is computed. The first 2 characters determine the subfolder in `.zerogit/objects/ab/`, and the remaining 38 characters form the filename.
  - Tree objects store directory listings mapping `blob <hash> <filename>`.
  - Commits snapshot the root tree hash, author, timestamp, and optional `parent <hash>` pointer.
* **Key Files:** [`src/object.cpp`](file:///d:/zeroGit/src/object.cpp), [`src/blob.cpp`](file:///d:/zeroGit/src/blob.cpp), [`src/tree.cpp`](file:///d:/zeroGit/src/tree.cpp), [`src/commit.cpp`](file:///d:/zeroGit/src/commit.cpp).

---

### 2. `OpenSSL / libcrypto` $\rightarrow$ Pure C++ RFC 3174 SHA-1 Engine
* **Normally:** In projects needing SHA-1 hashes, `libcrypto` (`EVP_DigestInit`, `SHA1()`) or Crypto++ is linked.
* **Instead:** Standalone RFC 3174 (FIPS PUB 180-1) SHA-1 engine implemented with standard `<cstdint>` and `<iomanip>`.
* **How it Works:**
  - Performs 512-bit message block padding with big-endian length appending.
  - Implements the 80 rounds of non-linear functions ($f_0$ through $f_{79}$) with circular left rotation bitwise macros `ROL32(value, bits)`.
  - Formats output into a 40-character lowercase hexadecimal string via `std::stringstream` and `std::hex`.
* **Key Files:** [`src/hash.cpp`](file:///d:/zeroGit/src/hash.cpp), [`src/hash.h`](file:///d:/zeroGit/src/hash.h).

---

### 3. `boost::filesystem` $\rightarrow$ `std::filesystem`
* **Normally:** C++ projects targeting cross-platform file iteration use `boost::filesystem` or platform-specific POSIX `opendir` / Win32 `FindFirstFile`.
* **Instead:** C++17 `std::filesystem` handles all directory creation, file existence verification, recursive directory traversal, and path normalization.
* **How it Works:**
  - `fs::create_directories(headsDir)` initializes `.zerogit/refs/heads/`.
  - `fs::recursive_directory_iterator(".", fs::directory_options::skip_permission_denied)` recursively stages entire directory trees during `zerogit add .`.
  - Path normalization ensures consistent Unix forward slashes (`/`) across Windows and Linux.
* **Key Files:** [`src/repository.cpp`](file:///d:/zeroGit/src/repository.cpp), [`src/commands/add.cpp`](file:///d:/zeroGit/src/commands/add.cpp).

---

### 4. `CLI11 / cxxopts` $\rightarrow$ Standard CLI Dispatcher
* **Normally:** Modern CLIs use large parsing libraries (`CLI11`, `cxxopts`, `argparse`) with extensive dependency trees.
* **Instead:** ZeroGit implements a robust command dispatcher using standard `argc`, `argv`, and `std::string` comparison with user-friendly error messages and usage documentation.
* **How it Works:**
  - Dispatches subcommands (`init`, `add`, `commit`, `status`, `log`, `branch`, `checkout`, `show`, `diff`, `rm`, `restore`, `reset`).
  - Validates argument count per command and prints targeted usage tips if sub-arguments are missing.
* **Key Files:** [`src/main.cpp`](file:///d:/zeroGit/src/main.cpp).

---

### 5. `diffutils / libxdiff` $\rightarrow$ Line-by-Line Unified Diff Calculation
* **Normally:** Diffing relies on GNU `diffutils` or linking `libxdiff`.
* **Instead:** ZeroGit reads the unstaged file from disk via `std::ifstream` and retrieves the staged blob from `.zerogit/objects/`.
* **How it Works:**
  - Splits both sources into line vectors (`std::vector<std::string>`).
  - Compares lines, detecting added (`+`), deleted (`-`), and unchanged lines.
  - Formats output in standard unified diff style with colored ANSI highlights.
* **Key Files:** [`src/commands/diff.cpp`](file:///d:/zeroGit/src/commands/diff.cpp).

---

### 6. `sqlite3 / leveldb` $\rightarrow$ Staging Area Index with `std::map` & File Streams
* **Normally:** Persistent key-value state is stored using SQLite, LevelDB, or BerkeleyDB.
* **Instead:** Staging area (`.zerogit/index`) is maintained as an in-memory `std::map<std::string, std::string>` sorted lexically by relative path.
* **How it Works:**
  - Persisted to disk via standard `std::ofstream` / `std::ifstream`.
  - Provides $O(\log N)$ file lookup, insertion, update, and deletion operations for staging.
* **Key Files:** [`src/index.cpp`](file:///d:/zeroGit/src/index.cpp), [`src/index.h`](file:///d:/zeroGit/src/index.h).

---

### 7. `nlohmann/json` $\rightarrow$ Null-Byte Header Serialization
* **Normally:** Modern tools serialize object structures using JSON or Protocol Buffers.
* **Instead:** ZeroGit adheres to Git's native object header format using `\0` (null byte) separators:
  ```text
  [type] [content_length]\0[content_bytes]
  ```
* **How it Works:**
  - Read operations use `std::string::find('\0')` to separate the header from raw binary payload without corrupting internal binary data.
* **Key Files:** [`src/object.cpp`](file:///d:/zeroGit/src/object.cpp), [`src/repository.cpp`](file:///d:/zeroGit/src/repository.cpp).

---

### 8. `fnmatch / glob` $\rightarrow$ Custom `.zerogitignore` Engine
* **Normally:** `.gitignore` parsing uses POSIX `fnmatch()`, PCRE2 regex engines, or globbing libraries.
* **Instead:** ZeroGit parses `.zerogitignore` with standard string trimming and prefix matching.
* **How it Works:**
  - Strips comments (`#`) and whitespace.
  - Distinguishes directory patterns (trailing `/`) from filename matchers (matching against `path.substr(last_slash)`).
* **Key Files:** [`src/repository.cpp`](file:///d:/zeroGit/src/repository.cpp).

---

### 9. `fmtlib / spdlog` $\rightarrow$ Standard Streams & Formatting
* **Normally:** CLI output formatting uses `{fmt}` or `spdlog`.
* **Instead:** Uses standard `<iostream>` (`std::cout`, `std::cerr`) and `<iomanip>` (`std::setw`, `std::setfill`).
* **Key Files:** Across all commands in `src/commands/`.

---

### 10. `colorama / rang` $\rightarrow$ Native ANSI Terminal Escapes
* **Normally:** Terminal colorization packages like `rang` or `termcolor` are added to dependencies.
* **Instead:** Uses direct standard ANSI escape sequences:
  - Green (`\033[32m`) for staged files and diff additions.
  - Red (`\033[31m`) for unstaged modifications and diff deletions.
  - Yellow (`\033[33m`) for commit hashes and branch highlights.
  - Reset (`\033[0m`) for standard text.
* **Key Files:** [`src/commands/status.cpp`](file:///d:/zeroGit/src/commands/status.cpp), [`src/commands/diff.cpp`](file:///d:/zeroGit/src/commands/diff.cpp).

---

### 11. `boost::algorithm::string` $\rightarrow$ Standard `<algorithm>` & `<string>` Primitives
* **Normally:** String operations like trimming, path normalization, splitting, and prefix checking use Boost.
* **Instead:** Composed from `std::string::find_first_not_of`, `std::string::rfind`, `std::replace`, and `std::istringstream`.
* **Key Files:** [`src/repository.cpp`](file:///d:/zeroGit/src/repository.cpp), [`src/commands/checkout.cpp`](file:///d:/zeroGit/src/commands/checkout.cpp).

---

## 🏆 Package Killer Spotlight: `libgit2`

`libgit2` is one of the most widely used libraries in developer tooling (powers IDEs, GitHub integrations, and automation engines).

ZeroGit proves that with clean software architecture and ISO C++17 standard primitives, the core version control workflows:
1. Snapshotting files as content-addressed blobs
2. Hierarchical tree construction
3. Cryptographic commit histories
4. Branch refs & HEAD pointer management
5. Three-way state comparison (Working Directory $\leftrightarrow$ Staging Index $\leftrightarrow$ HEAD Commit)
6. Branch switching conflict protection

can all be built **with 0 runtime dependencies**.
