#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <boost/program_options.hpp>
#include <boost/filesystem.hpp>
#include "FileInfo.h"
#include "FileScanner.h"
#include "DuplicateFinder.h"
#ifdef _WIN32
#include <windows.h>
#endif

namespace po = boost::program_options;
namespace fs = boost::filesystem;

// Вспомогательная функция для проверки маски (регистронезависимой)
bool matchesMask(const std::string& filename, const std::vector<std::string>& masks) {
    if (masks.empty()) return true; // Если маски не заданы, берем все файлы
    
    std::string lowerFilename = filename;
    std::transform(lowerFilename.begin(), lowerFilename.end(), lowerFilename.begin(), ::tolower);

    for (const auto& mask : masks) {
        std::string lowerMask = mask;
        std::transform(lowerMask.begin(), lowerMask.end(), lowerMask.begin(), ::tolower);
        
        // проверка через поиск подстроки (например, ".txt")
        if (lowerMask == "*" || lowerFilename.find(lowerMask) != std::string::npos) {
            return true;
        }
    }
    return false;
}

int main(int argc, char** argv) {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
     #endif

    try {
        // 1. Описываем параметры командной строки
        po::options_description desc("Допустимые опции");
        desc.add_options()
            ("help,h", "Показать справку")
            ("dir,d", po::value<std::vector<std::string>>()->multitoken()->required(), "Директории для сканирования")
            ("exclude,e", po::value<std::vector<std::string>>()->multitoken(), "Директории для исключения")
            ("level,l", po::value<int>()->default_value(0), "Уровень сканирования (0 - только текущая папка)")
            ("min-size,m", po::value<uintmax_t>()->default_value(1), "Минимальный размер файла (в байтах)")
            ("mask,M", po::value<std::vector<std::string>>()->multitoken(), "Маски имен файлов (например, .txt .jpg)")
            ("block-size,s", po::value<size_t>()->default_value(1024), "Размер блока чтения S (в байтах)");

        po::variables_map vm;
        po::store(po::parse_command_line(argc, argv, desc), vm);

        if (vm.count("help")) {
            std::cout << desc << "\n";
            return 0;
        }

        po::notify(vm);

        // 2. Извлекаем параметры
        std::vector<std::string> scanDirs = vm["dir"].as<std::vector<std::string>>();
        std::vector<std::string> excludeDirs;
        if (vm.count("exclude")) {
            excludeDirs = vm["exclude"].as<std::vector<std::string>>();
        }
        int level = vm["level"].as<int>();
        uintmax_t minSize = vm["min-size"].as<uintmax_t>();
        std::vector<std::string> masks;
        if (vm.count("mask")) {
            masks = vm["mask"].as<std::vector<std::string>>();
        }
        size_t blockSize = vm["block-size"].as<size_t>();

        // 3. Сканируем директории
        std::vector<FileInfo> allFiles;
        for (const auto& dir : scanDirs) {
            std::cout << "Сканирование: " << dir << std::endl;
            auto files = FileScanner::scan(dir, level, minSize);
            
            // Фильтрация по маскам и исключенным директориям
            for (auto& file : files) {
                bool isExcluded = false;
                for (const auto& exDir : excludeDirs) {
                    if (file.path.find(exDir) != std::string::npos) {
                        isExcluded = true;
                        break;
                    }
                }
                if (isExcluded) continue;

                // Извлекаем имя файла для проверки маски
                std::string filename = fs::path(file.path).filename().string();
                if (matchesMask(filename, masks)) {
                    allFiles.push_back(std::move(file));
                }
            }
        }

        if (allFiles.empty()) {
            std::cout << "Не найдено файлов, удовлетворяющих условиям." << std::endl;
            return 0;
        }

        std::cout << "Найдено файлов для анализа: " << allFiles.size() << std::endl;

        // 4. Ищем дубликаты
        DuplicateFinder finder(blockSize);
        auto duplicates = finder.findDuplicates(allFiles);

        // 5. Выводим результат
        if (duplicates.empty()) {
            std::cout << "\nФайлы-дубликаты не найдены." << std::endl;
        } else {
            std::cout << "\n=== НАЙДЕНЫ ДУБЛИКАТЫ ===" << std::endl;
            for (const auto& group : duplicates) {
                for (const auto* file : group) {
                    std::cout << file->path << std::endl;
                }
                std::cout << std::endl; 
            }
        }

    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }

    return 0;
}