/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** SnapshotParser.hpp
*/

    #ifndef SNAPSHOTPARSER_HPP
        #define SNAPSHOTPARSER_HPP
    #pragma once
    #include <vector>
    #include <cstdint>
    #include <cstring>
    #include <stdexcept>
    #include <iostream>
    #include "SnapshotStruct.hpp"

class SnapshotParser {
private:
    const uint8_t* buffer;
    size_t buffer_size;
    size_t offset;

public:
    SnapshotParser(const uint8_t* data, size_t size);

    template<typename T>
    T read();

    template<typename T>
    std::vector<T> readVector();

    GameSnapshot parse();
};

void onReceiveSnapshot(const uint8_t* data, size_t size);

#endif
