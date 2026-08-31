#include "repository.h"
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <vector>
#include <algorithm>
#include <cstring>

namespace fs = std::filesystem;

Repository::Repository(const std::string& path)
: path(path) {
}

bool Repository::exists() const {
	return fs::exists(fs::path(path) / ".zerogit");
}

std::string Repository::getGitDir() const {
	return (fs::path(path) / ".zerogit").string();
}

std::string Repository::getObjectsDir() const {
	return (fs::path(path) / ".zerogit" / "objects").string();
}

std::string Repository::loadObject(const std::string& hash) const {
	if (hash.size() < 2) {
		return "";
	}
	fs::path objPath = fs::path(getObjectsDir()) / hash.substr(0, 2) / hash.substr(2);
	if (!fs::exists(objPath)) {
		return "";
	}
	std::ifstream file(objPath, std::ios::binary);
	if (!file) {
		return "";
	}
	// Read entire file
	std::string content(
		(std::istreambuf_iterator<char>(file)),
		std::istreambuf_iterator<char>());
	// Find the null terminator that separates header from content
	size_t nullPos = content.find('\0');
	if (nullPos == std::string::npos) {
		return "";
	}
	// The content after the null is the actual object data
	return content.substr(nullPos + 1);
}

std::string Repository::getHeadCommitHash() const {
	fs::path headPath = fs::path(getGitDir()) / "HEAD";
	if (!fs::exists(headPath)) {
		return "";
	}
	std::ifstream headFile(headPath);
	std::string head;
	std::getline(headFile, head);
	// Trim whitespace
	head.erase(0, head.find_first_not_of(" \t\n\r"));
	head.erase(head.find_last_not_of(" \t\n\r") + 1);

	if (head.rfind("ref: refs/heads/", 0) == 0) {
		// Symbolic reference
		std::string branch = head.substr(16); // length of "ref: refs/heads/"
		fs::path refPath = fs::path(getGitDir()) / "refs" / "heads" / branch;
		if (!fs::exists(refPath)) {
			return "";
		}
		std::ifstream refFile(refPath);
		std::string refHash;
		std::getline(refFile, refHash);
		refHash.erase(0, refHash.find_first_not_of(" \t\n\r"));
		refHash.erase(refHash.find_last_not_of(" \t\n\r") + 1);
		return refHash;
	} else {
		// Assume direct hash
		return head;
	}
}

void Repository::loadIgnorePatterns() const {
	if (ignorePatternsLoaded) {
		return;
	}
	ignorePatterns.clear();
	fs::path ignorePath = fs::path(path) / ".zerogitignore";
	if (!fs::exists(ignorePath)) {
		ignorePatternsLoaded = true;
		return;
	}
	std::ifstream file(ignorePath);
	std::string line;
	while (std::getline(file, line)) {
		// Trim whitespace
		line.erase(0, line.find_first_not_of(" \t\n\r"));
		line.erase(line.find_last_not_of(" \t\n\r") + 1);
		if (line.empty() || line[0] == '#') {
			continue;
		}
		ignorePatterns.push_back(line);
	}
	ignorePatternsLoaded = true;
}

bool Repository::isIgnored(const std::string& filePath) const {
	loadIgnorePatterns();
	// Normalize path separators
	std::string normalized = filePath;
	std::replace(normalized.begin(), normalized.end(), '\\', '/');
	// Remove leading "./" if present
	if (normalized.rfind("./", 0) == 0) {
		normalized = normalized.substr(2);
	}
	for (const std::string& pattern : ignorePatterns) {
		std::string p = pattern;
		std::replace(p.begin(), p.end(), '\\', '/');
		// Ignore leading "./" in pattern as well
		if (p.rfind("./", 0) == 0) {
			p = p.substr(2);
		}
		if (p.empty()) {
			continue;
		}
		if (p.back() == '/') {
			// Directory prefix
			if (normalized.rfind(p, 0) == 0) {
				return true;
			}
		} else {
			// Check if the basename matches
			size_t slashPos = normalized.find_last_of('/');
			std::string basename = (slashPos == std::string::npos) ? normalized : normalized.substr(slashPos + 1);
			if (basename == p) {
				return true;
			}
			// Also check if the pattern is a path prefix without slash? We'll skip for now.
		}
	}
	return false;
}

void Repository::init() {
	fs::path gitDir = fs::path(path) / ".zerogit";
	fs::path objectsDir = gitDir / "objects";
	fs::path refsDir = gitDir / "refs";
	fs::path headsDir = refsDir / "heads";


	if (fs::exists(gitDir)) {
	    throw std::runtime_error("Repository already exists");
	}

	fs::create_directories(objectsDir);
	fs::create_directories(headsDir);

	std::ofstream headFile(gitDir / "HEAD");
	headFile << "ref: refs/heads/main\n";
	headFile.close();


}