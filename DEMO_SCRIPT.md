# 🎬 ZeroGit — 5-Minute Demo Video Recording Script

> **Hackathon:** Zero Dependency 2026 (Hackathon Raptors)  
> **Track:** Track A — Developer Tools & CLI  
> **Target Package Replaced:** `libgit2` (Complete zero-dependency Git implementation)  
> **Target Video Duration:** 4:30 – 5:00 Minutes

---

## ⏱️ Video Structure & Timeline

```text
[0:00 - 0:45] 1. Introduction & Zero-Dependency Pitch
[0:45 - 1:30] 2. One-Command Build & Zero Dependency Proof
[1:30 - 3:00] 3. Live Terminal Demo of ZeroGit Core Workflow
[3:00 - 4:00] 4. Advanced Features (Branching, Diff, Safety, Ignore, Reset)
[4:00 - 4:45] 5. Architecture & STDLIB.md Package Killer Highlights
[4:45 - 5:00] 6. Automated Test Suite Run & Conclusion
```

---

## 🎙️ Step-by-Step Script & Command Guide

### Section 1: Intro (0:00 – 0:45)
* **Visual:** Show GitHub Repository (`https://github.com/Akarshb23/zeroGit`) on screen.
* **What to say:**
  > "Hi everyone, this is ZeroGit, our submission for the Zero Dependency 2026 Hackathon under Track A: Developer Tools & CLI.
  > Modern developer tooling heavily relies on huge libraries like `libgit2`, `OpenSSL`, and `boost`. For this 72-hour challenge, we built a complete, working Git version-control system entirely from scratch in ISO C++17 with exactly ZERO third-party runtime dependencies."

---

### Section 2: One-Command Build & Dependency Proof (0:45 – 1:30)
* **Visual:** Open terminal and show `vcpkg.json` and `DEPENDENCY_PROOF.md`.
* **Run command:**
  ```cmd
  type vcpkg.json
  .\build.bat
  ```
  *(Or on Linux/macOS: `./build.sh`)*
* **What to say:**
  > "As you can see in `vcpkg.json`, our dependency manifest is 100% empty.
  > With a single command — `build.bat` or `cmake -B build && cmake --build build` — ZeroGit compiles natively using only standard C++17 library headers. We don't link OpenSSL or any external crypto library; our SHA-1 engine is implemented directly in standard C++."

---

### Section 3: Live Terminal Demo — Core Workflow (1:30 – 3:00)
* **Visual:** Switch to a fresh clean folder (e.g. `mkdir demo && cd demo`).
* **Run commands:**
  ```cmd
  ..\build\zerogit.exe init
  echo "Hello, Zero Dependency 2026!" > app.txt
  ..\build\zerogit.exe status
  ..\build\zerogit.exe add app.txt
  ..\build\zerogit.exe commit "Initial commit: create app.txt"
  ..\build\zerogit.exe log
  ```
* **What to say:**
  > "Let's test it live. 
  > 1. We run `zerogit init` — it creates the `.zerogit` store, object database, and HEAD reference.
  > 2. We create `app.txt` and run `zerogit status`. Notice the colored output detecting untracked files.
  > 3. `zerogit add app.txt` stages the file into our in-memory sorted index.
  > 4. `zerogit commit` packages the working tree into a cryptographic tree object and commit snapshot.
  > 5. `zerogit log` displays the full commit history and SHA-1 object hash."

---

### Section 4: Advanced Features (3:00 – 4:00)
* **Visual:** Demonstrate branching, diff, restore, and safety.
* **Run commands:**
  ```cmd
  ..\build\zerogit.exe branch feature
  ..\build\zerogit.exe checkout feature
  echo "Adding authentication logic" >> app.txt
  ..\build\zerogit.exe diff
  ..\build\zerogit.exe add .
  ..\build\zerogit.exe commit "Add auth logic on feature branch"
  ..\build\zerogit.exe log
  ..\build\zerogit.exe checkout main
  ```
* **What to say:**
  > "ZeroGit supports full branch lifecycle management:
  > - We create and switch to a `feature` branch with `zerogit branch` and `zerogit checkout`.
  > - When we modify files, `zerogit diff` performs line-by-line unified diff comparison with colored output.
  > - We can stage recursively using `zerogit add .` and commit to the branch.
  > - ZeroGit also includes safety checks: it protects uncommitted changes from being overwritten during branch switching."

---

### Section 5: Architecture & STDLIB.md Highlights (4:00 – 4:45)
* **Visual:** Show `STDLIB.md` on screen.
* **What to say:**
  > "In our `STDLIB.md`, we documented 11 full package substitutions:
  > - `libgit2` was replaced by our custom content-addressable storage engine.
  > - `OpenSSL` was replaced by an RFC 3174 compliant pure C++ SHA-1 implementation.
  > - `boost::filesystem` was replaced with C++17 `std::filesystem`.
  > - `diffutils` was replaced with our internal line-by-line LCS diff generator.
  > - And `sqlite3` was replaced with sorted standard maps and stream persistence."

---

### Section 6: Automated Test Suite & Wrap-Up (4:45 – 5:00)
* **Visual:** Run `tests\run_tests.bat`.
* **Run command:**
  ```cmd
  ..\tests\run_tests.bat
  ```
* **What to say:**
  > "To guarantee correctness across all edge cases, we built an automated end-to-end test suite testing repository initialization, staging, commits, logs, branches, diffs, resets, restores, and `.zerogitignore`.
  > As you can see, all 12 tests pass with zero warnings.
  > Thank you for watching our ZeroGit demo for the Zero Dependency 2026 Hackathon!"

---

## 💡 Quick Recording Tips
1. **Screen Resolution:** 1080p (1920x1080) with a clean terminal prompt and clear font (e.g. Consolas / Cascadia Code 16pt+).
2. **Audio:** Clear microphone audio without background noise.
3. **Upload:** Upload the MP4 video to **YouTube (Unlisted or Public)**, **Loom**, or **Google Drive** (Anyone with link can view).
4. **Paste Link:** Paste the link into the `README.md` under the **Demo Video** section.
