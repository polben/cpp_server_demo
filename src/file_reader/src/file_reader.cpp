#include "file_reader.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>


#ifndef PROJECT_ROOT_DIR
#error "PROJECT_ROOT_DIR is not defined. Add it with target_compile_definitions in CMake."
#endif

FileReader::FileReader() {
    readableDirectories.push_back(getWebDirectory());

    for (const auto& dir : readableDirectories) {
        for (const auto& entry :
             std::filesystem::recursive_directory_iterator(dir))
        {
            if (!entry.is_regular_file()) {
                continue;
            }

            std::string filePath = entry.path().generic_string();

            reversedFilePaths.push_back({
                reverseString(filePath),
                entry.path()
            });
        }
    }

    std::sort(
        reversedFilePaths.begin(),
        reversedFilePaths.end(),
        [](const ReversedFilePath& a, const ReversedFilePath& b) {
            return a.reversed < b.reversed;
        }
    );


}

FileReader& FileReader::getInstance() {
    static FileReader instance;
    return instance;
}

std::filesystem::path FileReader::getProjectRootDirectory()
{
    return std::filesystem::path(PROJECT_ROOT_DIR);
}

std::filesystem::path FileReader::getWebDirectory()
{
    return getProjectRootDirectory() / "src" / "www";
}

const ReversedFilePath* FileReader::findFile(
    const std::string& partialPath
) const
{
    std::string reversedQuery = reverseString(partialPath);

    auto it = std::lower_bound(
        reversedFilePaths.begin(),
        reversedFilePaths.end(),
        reversedQuery,
        [](const ReversedFilePath& file, const std::string& query) {
            return file.reversed < query;
        }
    );

    if (it != reversedFilePaths.end() &&
        it->reversed.compare(0, reversedQuery.size(), reversedQuery) == 0)
    {
        return &(*it);
    }

    return nullptr;
}


bool FileReader::pathExists(const std::string& partialPath) {
    return getInstance().findFile(partialPath) != nullptr;
}



bool FileReader::readTextFile(
    const std::string& partialPath,
    std::string& contentOut
)
{
    const auto* file = getInstance().findFile(partialPath);

    if (!file) {
        std::cerr << "File not found: " << partialPath << '\n';
        return false;
    }

    return readFile(file->original, contentOut);
}



bool FileReader::readFile(
    const std::filesystem::path& path,
    std::string& textOut
)
{
    std::ifstream file(path);

    if (!file.is_open())
    {
        std::cerr << "Failed to open text file: "
                  << path
                  << '\n';

        return false;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    textOut = buffer.str();

    return true;
}

