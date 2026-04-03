#include "ReservoirArray.h"

#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>

ReservoirArray::ReservoirArray() : data(new Reservoir[2]), size(0), capacity(2) {}

ReservoirArray::ReservoirArray(int initialCapacity)
    : data(new Reservoir[initialCapacity > 0 ? initialCapacity : 2]), size(0), capacity(initialCapacity > 0 ? initialCapacity : 2) {
}

ReservoirArray::ReservoirArray(const ReservoirArray& other)
    : data(new Reservoir[other.capacity]), size(other.size), capacity(other.capacity) {
    for (int i = 0; i < size; ++i) {
        data[i] = other.data[i];
    }
}

ReservoirArray& ReservoirArray::operator=(const ReservoirArray& other) {
    if (this != &other) {
        Reservoir* newData = new Reservoir[other.capacity];
        for (int i = 0; i < other.size; ++i) {
            newData[i] = other.data[i];
        }

        delete[] data;
        data = newData;
        size = other.size;
        capacity = other.capacity;
    }
    return *this;
}

ReservoirArray::~ReservoirArray() {
    delete[] data;
}

void ReservoirArray::resize(int newCapacity) {
    if (newCapacity <= capacity) {
        return;
    }

    Reservoir* newData = new Reservoir[newCapacity];
    for (int i = 0; i < size; ++i) {
        newData[i] = data[i];
    }

    delete[] data;
    data = newData;
    capacity = newCapacity;
}

int ReservoirArray::getSize() const {
    return size;
}

bool ReservoirArray::isEmpty() const {
    return size == 0;
}

void ReservoirArray::add(const Reservoir& reservoir) {
    if (size >= capacity) {
        resize(capacity * 2);
    }
    data[size++] = reservoir;
}

bool ReservoirArray::removeAt(int index) {
    if (index < 0 || index >= size) {
        return false;
    }

    for (int i = index; i < size - 1; ++i) {
        data[i] = data[i + 1];
    }
    --size;
    return true;
}

void ReservoirArray::clear() {
    size = 0;
}

void ReservoirArray::printAll() const {
    if (isEmpty()) {
        std::cout << "Масив водойм порожній.\n\n";
        return;
    }

    for (int i = 0; i < size; ++i) {
        std::cout << "===== Водойма #" << i + 1 << " =====\n";
        data[i].print();
    }
}

Reservoir& ReservoirArray::operator[](int index) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Неправильний індекс.");
    }
    return data[index];
}

const Reservoir& ReservoirArray::operator[](int index) const {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Неправильний індекс.");
    }
    return data[index];
}

bool ReservoirArray::saveToTextFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) {
        return false;
    }

    out << size << '\n';
    for (int i = 0; i < size; ++i) {
        data[i].writeText(out);
    }

    return true;
}

bool ReservoirArray::loadFromTextFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        return false;
    }

    int newSize = 0;
    in >> newSize;
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (newSize < 0) {
        return false;
    }

    clear();
    if (newSize > capacity) {
        resize(newSize * 2);
    }

    for (int i = 0; i < newSize; ++i) {
        Reservoir temp;
        temp.readText(in);
        add(temp);
    }

    return true;
}

bool ReservoirArray::saveToBinaryFile(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) {
        return false;
    }

    out.write(reinterpret_cast<const char*>(&size), sizeof(size));
    for (int i = 0; i < size; ++i) {
        data[i].writeBinary(out);
    }

    return true;
}

bool ReservoirArray::loadFromBinaryFile(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) {
        return false;
    }

    int newSize = 0;
    in.read(reinterpret_cast<char*>(&newSize), sizeof(newSize));
    if (!in || newSize < 0) {
        return false;
    }

    clear();
    if (newSize > capacity) {
        resize(newSize * 2);
    }

    for (int i = 0; i < newSize; ++i) {
        Reservoir temp;
        temp.readBinary(in);
        add(temp);
    }

    return true;
}

