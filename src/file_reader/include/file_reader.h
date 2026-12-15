#pragma once

#include <filesystem>
#include <string>
#include <vector>

class SourceFile;


enum SourceReadMode{
    ALL = 0,
    IGNORE_TESTS = 1,
};

struct ReversedFilePath {
    std::string reversed;
    std::filesystem::path original;
};


class FileReader
{

public:
    // Get the singleton instance.
    static FileReader& getInstance();

    // Prevent copying and moving.
    FileReader(const FileReader&) = delete;
    FileReader& operator=(const FileReader&) = delete;

    FileReader(FileReader&&) = delete;
    FileReader& operator=(FileReader&&) = delete;

private:
    FileReader();

public:
    [[nodiscard]]
    static bool readTextFile(
        const std::string& partialPath,
        std::string& contentOut
    );

    static bool pathExists(const std::string& filePath);

    static std::filesystem::path ProjectRootDirectory() { return getProjectRootDirectory(); }
private:
    const ReversedFilePath* findFile(const std::string& partialPath) const;

    static bool readFile(
        const std::filesystem::path& path,
        std::string& textOut
    );

    static std::filesystem::path getProjectRootDirectory();
    static std::filesystem::path getWebDirectory();

    static std::string reverseString(const std::string& str)
    {
        return std::string(str.rbegin(), str.rend());
    }

private:
    static bool shouldStoreFile(const std::filesystem::path& path, const SourceReadMode& readMode);
    std::vector<std::filesystem::path> readableDirectories;

    std::vector<ReversedFilePath> reversedFilePaths;
};