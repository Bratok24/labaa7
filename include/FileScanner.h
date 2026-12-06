#pragma once
#include <vector>
#include <string>
#include <boost/filesystem.hpp>
#include <iostream>
#include "FileInfo.h"

namespace fs = boost::filesystem;

class FileScanner {
public:
    // Сканирует директорию с заданным уровнем вложенности
    static std::vector<FileInfo> scan(const std::string& dirPath, int level, uintmax_t minSize) {
        std::vector<FileInfo> files;
        
        if (!fs::exists(dirPath) || !fs::is_directory(dirPath)) {
            std::cerr << "Предупреждение: директория не найдена: " << dirPath << std::endl;
            return files;
        }

        // Если level == 0, то рекурсивный итератор не должен заходить вглубь
        if (level == 0) {
            for (const auto& entry : fs::directory_iterator(dirPath)) {
                if (fs::is_regular_file(entry.path())) {
                    uintmax_t size = fs::file_size(entry.path());
                    if (size > minSize) {
                        files.emplace_back(entry.path().string(), size);
                    }
                }
            }
        } else {
            // Рекурсивный обход (для level > 0)
            for (const auto& entry : fs::recursive_directory_iterator(dirPath)) {
                if (fs::is_regular_file(entry.path())) {
                    uintmax_t size = fs::file_size(entry.path());
                    if (size > minSize) {
                        files.emplace_back(entry.path().string(), size);
                    }
                }
            }
        }
        
        return files;
    }
};