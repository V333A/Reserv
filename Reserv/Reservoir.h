#pragma once
#ifndef RESERVOIR_H
#define RESERVOIR_H

#include <iostream>
#include <string>

class Reservoir {
private:
    char* name;
    std::string type;
    double width;
    double length;
    double maxDepth;

    void copyName(const char* source);

public:
    Reservoir();
    explicit Reservoir(const char* name);
    Reservoir(const char* name, const std::string& type, double width, double length, double maxDepth);
    Reservoir(const Reservoir& other);
    Reservoir& operator=(const Reservoir& other);
    ~Reservoir();

    void setName(const char* newName);
    void setType(const std::string& newType);
    void setWidth(double newWidth);
    void setLength(double newLength);
    void setMaxDepth(double newMaxDepth);

    const char* getName() const;
    const std::string& getType() const;
    double getWidth() const;
    double getLength() const;
    double getMaxDepth() const;

    double calculateVolume() const;
    double calculateSurfaceArea() const;
    bool isSameType(const Reservoir& other) const;
    int compareSurfaceArea(const Reservoir& other) const;
    Reservoir clone() const;
    void print() const;

    void writeText(std::ostream& out) const;
    void readText(std::istream& in);
    void writeBinary(std::ostream& out) const;
    void readBinary(std::istream& in);
};

#endif