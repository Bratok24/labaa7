#pragma once
#include <vector>
#include <map>
#include <iostream>
#include "FileInfo.h"

class DuplicateFinder {
private:
    size_t blockSize;

public:
    DuplicateFinder(size_t S) : blockSize(S) {}

    std::vector<std::vector<FileInfo*>> findDuplicates(std::vector<FileInfo>& files) {
        // Шаг 1: Группирую файлы по размеру.
        // Файлы разного размера не могут быть дубликатами.
        std::map<uintmax_t, std::vector<FileInfo*>> sizeGroups;
        for (auto& file : files) {
            sizeGroups[file.size].push_back(&file);
        }

        std::vector<std::vector<FileInfo*>> duplicateGroups;

        // Шаг 2: Для каждой группы одинакового размера проверяю содержимое
        for (auto& pair : sizeGroups) {
            auto& group = pair.second;
            
            // Если в группе только один файл с таким размером — он уникален
            if (group.size() < 2) continue;

            // Здесь реализую ленивое сравнение (Lazy I/O)
            std::vector<std::vector<FileInfo*>> currentDuplicates;
            std::vector<bool> isChecked(group.size(), false);

            for (size_t i = 0; i < group.size(); ++i) {
                if (isChecked[i]) continue;

                std::vector<FileInfo*> currentGroup = { group[i] };
                isChecked[i] = true;

                for (size_t j = i + 1; j < group.size(); ++j) {
                    if (isChecked[j]) continue;

                    // Сравниваю файлы блоками!
                    if (areFilesEqual(*group[i], *group[j])) {
                        currentGroup.push_back(group[j]);
                        isChecked[j] = true;
                    }
                }

                // Если нашли хотя бы одну пару дубликатов
                if (currentGroup.size() > 1) {
                    duplicateGroups.push_back(currentGroup);
                }
            }
        }

        return duplicateGroups;
    }

private:
    // Сравнение двух файлов по блокам с использованием кэша хэшей
    bool areFilesEqual(FileInfo& a, FileInfo& b) {
        // Количество блоков (размер файла / размер блока)
        size_t numBlocks = (a.size + blockSize - 1) / blockSize; 

        for (size_t i = 0; i < numBlocks; ++i) {
            // Если хэши блоков не совпали — файлы разные, дальше не читаем!
            if (a.getBlockHash(i, blockSize) != b.getBlockHash(i, blockSize)) {
                return false;
            }
        }
        // Если все блоки совпали — файлы идентичны
        return true; 
    }
};