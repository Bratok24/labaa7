#pragma once
#include <string>
#include <fstream>
#include <vector>
#include <cstdint>
#include <boost/crc.hpp>

class FileInfo {
public:
    std::string path;
    uintmax_t size;
    
    mutable std::vector<uint32_t> blockHashes; 
    mutable std::ifstream stream;

    FileInfo(const std::string& p, uintmax_t s) : path(p), size(s) {}


    FileInfo(const FileInfo&) = delete;
    FileInfo& operator=(const FileInfo&) = delete;
    FileInfo(FileInfo&&) = default;
    FileInfo& operator=(FileInfo&&) = default;

    // Метод для получения хэша блока по индексу
    // Если хэш уже в кэше — возвращаем его. Если нет — читаем с диска.
    uint32_t getBlockHash(size_t blockIndex, size_t blockSize) const {
        // Если в кэше уже есть этот блок, возвращаем его
        if (blockIndex < blockHashes.size()) {
            return blockHashes[blockIndex];
        }

        // Если поток не открыт — открываем
        if (!stream.is_open()) {
            stream.open(path, std::ios::binary);
            if (!stream) {
                throw std::runtime_error("Не удалось открыть файл: " + path);
            }
        }

        // Перемещаемся на нужную позицию
        stream.seekg(blockIndex * blockSize, std::ios::beg);
        
        // Читаем блок (с учетом дополнения нулями)
        std::vector<char> buffer(blockSize, 0);
        stream.read(buffer.data(), blockSize);
        
        // Считаем CRC32 хэш
        boost::crc_32_type crc;
        crc.process_bytes(buffer.data(), blockSize);
        
        uint32_t hash = crc.checksum();
        
        // Сохраняем в кэш (чтобы больше не читать этот блок)
        blockHashes.push_back(hash);
        
        return hash;
    }
};