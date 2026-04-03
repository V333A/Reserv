#pragma once
#ifndef RESERVOIR_ARRAY_H
#define RESERVOIR_ARRAY_H

#include "Reservoir.h"

#include <string>

class ReservoirArray {
private:
    Reservoir* data;
    int size;
    int capacity;

    void resize(int newCapacity);

public:
    ReservoirArray();
    explicit ReservoirArray(int initialCapacity);
    ReservoirArray(const ReservoirArray& other);
    ReservoirArray& operator=(const ReservoirArray& other);
    ~ReservoirArray();

    int getSize() const;
    bool isEmpty() const;

    void add(const Reservoir& reservoir);
    bool removeAt(int index);
    void clear();
    void printAll() const;

    Reservoir& operator[](int index);
    const Reservoir& operator[](int index) const;

    bool saveToTextFile(const std::string& filename) const;
    bool loadFromTextFile(const std::string& filename);
    bool saveToBinaryFile(const std::string& filename) const;
    bool loadFromBinaryFile(const std::string& filename);
};

#endif
