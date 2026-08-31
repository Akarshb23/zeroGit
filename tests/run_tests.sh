#!/usr/bin/env bash
# ZeroGit - Automated End-to-End Test Suite for Unix/Linux/macOS
# Zero external runtime dependencies.

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"
EXE="$PROJECT_ROOT/build/zerogit"

if [ ! -f "$EXE" ]; then
    echo "[ERROR] zerogit binary not found at $EXE!"
    echo "Please run ./build.sh first."
    exit 1
fi

TEST_SANDBOX="$PROJECT_ROOT/test_sandbox_unix"
rm -rf "$TEST_SANDBOX"
mkdir -p "$TEST_SANDBOX"
cd "$TEST_SANDBOX"

PASSED=0
FAILED=0

echo "==================================================="
echo "[ZeroGit] Running Automated End-to-End Test Suite"
echo "==================================================="

# Test 1
echo "[TEST 1] Initializing repository..."
"$EXE" init
if [ -f ".zerogit/HEAD" ]; then
    echo "[PASS] Test 1: zerogit init created .zerogit and HEAD."
    ((PASSED++))
else
    echo "[FAIL] Test 1: zerogit init failed!"
    ((FAILED++))
fi

# Test 2
echo "[TEST 2] Checking initial status..."
"$EXE" status | grep -q "main" && {
    echo "[PASS] Test 2: zerogit status identified main branch."
    ((PASSED++))
} || {
    echo "[FAIL] Test 2: zerogit status failed!"
    ((FAILED++))
}

# Test 3
echo "[TEST 3] Creating file and staging..."
echo "Hello ZeroGit" > hello.txt
"$EXE" add hello.txt
if [ -f ".zerogit/index" ]; then
    echo "[PASS] Test 3: zerogit add staged file into index."
    ((PASSED++))
else
    echo "[FAIL] Test 3: zerogit add failed!"
    ((FAILED++))
fi

# Test 4
echo "[TEST 4] Creating first commit..."
"$EXE" commit "Initial commit for testing"
if [ -f ".zerogit/refs/heads/main" ]; then
    echo "[PASS] Test 4: zerogit commit updated branch ref."
    ((PASSED++))
else
    echo "[FAIL] Test 4: zerogit commit failed!"
    ((FAILED++))
fi

# Test 5
echo "[TEST 5] Checking commit history with log..."
"$EXE" log | grep -q "Initial commit for testing" && {
    echo "[PASS] Test 5: zerogit log displayed commit message."
    ((PASSED++))
} || {
    echo "[FAIL] Test 5: zerogit log failed!"
    ((FAILED++))
fi

# Test 6
echo "[TEST 6] Branching and switching..."
"$EXE" branch feature-test
"$EXE" checkout feature-test
grep -q "feature-test" .zerogit/HEAD && {
    echo "[PASS] Test 6: Branch & checkout switched HEAD to feature-test."
    ((PASSED++))
} || {
    echo "[FAIL] Test 6: Branch/checkout failed!"
    ((FAILED++))
fi

# Test 7
echo "[TEST 7] Recursive staging with add . ..."
echo "Feature work" > feature.txt
"$EXE" add .
"$EXE" commit "Add feature.txt on feature branch"
"$EXE" log | grep -q "Add feature.txt" && {
    echo "[PASS] Test 7: Recursive add & commit passed."
    ((PASSED++))
} || {
    echo "[FAIL] Test 7: Recursive add/commit failed!"
    ((FAILED++))
fi

# Test 8
echo "[TEST 8] Switching back to main branch..."
"$EXE" checkout main
grep -q "main" .zerogit/HEAD && {
    echo "[PASS] Test 8: Switched back to main branch successfully."
    ((PASSED++))
} || {
    echo "[FAIL] Test 8: Branch switch failed!"
    ((FAILED++))
fi

# Test 9
echo "[TEST 9] Testing diff on modified file..."
echo "Modified content" >> hello.txt
"$EXE" diff > diff.txt
if [ -s diff.txt ]; then
    echo "[PASS] Test 9: zerogit diff generated diff output."
    ((PASSED++))
else
    echo "[FAIL] Test 9: zerogit diff failed!"
    ((FAILED++))
fi

# Test 10
echo "[TEST 10] Testing restore command..."
"$EXE" restore hello.txt
"$EXE" status | grep -v "modified: hello.txt" > /dev/null && {
    echo "[PASS] Test 10: zerogit restore restored file cleanly."
    ((PASSED++))
} || {
    echo "[FAIL] Test 10: zerogit restore failed!"
    ((FAILED++))
fi

# Test 11
echo "[TEST 11] Testing .zerogitignore..."
echo "ignored_file.tmp" > .zerogitignore
echo "Temporary secret" > ignored_file.tmp
"$EXE" status | grep -v "ignored_file.tmp" > /dev/null && {
    echo "[PASS] Test 11: .zerogitignore ignored target file."
    ((PASSED++))
} || {
    echo "[FAIL] Test 11: .zerogitignore failed!"
    ((FAILED++))
fi

# Test 12
echo "[TEST 12] Testing index reset..."
echo "Staging temp" > temp.txt
"$EXE" add temp.txt
"$EXE" reset
"$EXE" status | grep -v "Changes to be committed" > /dev/null && {
    echo "[PASS] Test 12: zerogit reset unstaged entries."
    ((PASSED++))
} || {
    echo "[FAIL] Test 12: zerogit reset failed!"
    ((FAILED++))
fi

cd "$PROJECT_ROOT"
rm -rf "$TEST_SANDBOX"

echo ""
echo "==================================================="
echo "[TEST SUMMARY] Total Passed: $PASSED / 12, Failed: $FAILED"
echo "==================================================="

if [ "$FAILED" -ne 0 ]; then
    exit 1
fi
exit 0
