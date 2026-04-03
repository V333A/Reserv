#include "Reservoir.h"

#include <cstring>
#include <fstream>
#include <limits>
#include <stdexcept>

void Reservoir::copyName(const char* source) {
    delete[] name;
    if (source == nullptr) {
        name = new char[1];
        name[0] = '\0';
        return;
    }

    size_t len = std::strlen(source);
    name = new char[len + 1];
    strcpy_s(name, strlen(source) + 1, source);
}

Reservoir::Reservoir() : name(nullptr), type("невідомий"), width(0), length(0), maxDepth(0) {
    copyName("Без назви");
}

Reservoir::Reservoir(const char* name) : name(nullptr), type("невідомий"), width(0), length(0), maxDepth(0) {
    copyName(name);
}

Reservoir::Reservoir(const char* name, const std::string& type, double width, double length, double maxDepth)
    : name(nullptr), type(type), width(width), length(length), maxDepth(maxDepth) {
    copyName(name);
}

Reservoir::Reservoir(const Reservoir& other)
    : name(nullptr), type(other.type), width(other.width), length(other.length), maxDepth(other.maxDepth) {
    copyName(other.name);
}

Reservoir& Reservoir::operator=(const Reservoir& other) {
    if (this != &other) {
        copyName(other.name);
        type = other.type;
        width = other.width;
        length = other.length;
        maxDepth = other.maxDepth;
    }
    return *this;
}

Reservoir::~Reservoir() {
    delete[] name;
}

void Reservoir::setName(const char* newName) {
    copyName(newName);
}

void Reservoir::setType(const std::string& newType) {
    type = newType;
}

void Reservoir::setWidth(double newWidth) {
    width = newWidth >= 0 ? newWidth : 0;
}

void Reservoir::setLength(double newLength) {
    length = newLength >= 0 ? newLength : 0;
}

void Reservoir::setMaxDepth(double newMaxDepth) {
    maxDepth = newMaxDepth >= 0 ? newMaxDepth : 0;
}

const char* Reservoir::getName() const {
    return name;
}

const std::string& Reservoir::getType() const {
    return type;
}

double Reservoir::getWidth() const {
    return width;
}

double Reservoir::getLength() const {
    return length;
}

double Reservoir::getMaxDepth() const {
    return maxDepth;
}

double Reservoir::calculateVolume() const {
    return width * length * maxDepth;
}

double Reservoir::calculateSurfaceArea() const {
    return width * length;
}

bool Reservoir::isSameType(const Reservoir& other) const {
    return type == other.type;
}

int Reservoir::compareSurfaceArea(const Reservoir& other) const {
    if (!isSameType(other)) {
        throw std::logic_error("Неможливо порівняти площу водойм різного типу.");
    }

    double currentArea = calculateSurfaceArea();
    double otherArea = other.calculateSurfaceArea();

    if (currentArea < otherArea) return -1;
    if (currentArea > otherArea) return 1;
    return 0;
}

Reservoir Reservoir::clone() const {
    return Reservoir(*this);
}

void Reservoir::print() const {
    std::cout << "Назва: " << name << '\n'
        << "Тип: " << type << '\n'
        << "Ширина: " << width << '\n'
        << "Довжина: " << length << '\n'
        << "Макс. глибина: " << maxDepth << '\n'
        << "Площа поверхні: " << calculateSurfaceArea() << '\n'
        << "Об'єм: " << calculateVolume() << "\n\n";
}

void Reservoir::writeText(std::ostream& out) const {
    out << name << '\n'
        << type << '\n'
        << width << ' ' << length << ' ' << maxDepth << '\n';
}

void Reservoir::readText(std::istream& in) {
    std::string lineName;
    std::string lineType;

    std::getline(in >> std::ws, lineName);
    std::getline(in, lineType);
    in >> width >> length >> maxDepth;
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    setName(lineName.c_str());
    type = lineType;
}

void Reservoir::writeBinary(std::ostream& out) const {
    size_t nameLen = std::strlen(name);
    size_t typeLen = type.size();

    out.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
    out.write(name, static_cast<std::streamsize>(nameLen));

    out.write(reinterpret_cast<const char*>(&typeLen), sizeof(typeLen));
    out.write(type.c_str(), static_cast<std::streamsize>(typeLen));

    out.write(reinterpret_cast<const char*>(&width), sizeof(width));
    out.write(reinterpret_cast<const char*>(&length), sizeof(length));
    out.write(reinterpret_cast<const char*>(&maxDepth), sizeof(maxDepth));
}

void Reservoir::readBinary(std::istream& in) {
    size_t nameLen = 0;
    size_t typeLen = 0;

    in.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
    char* tempName = new char[nameLen + 1];
    in.read(tempName, static_cast<std::streamsize>(nameLen));
    tempName[nameLen] = '\0';

    in.read(reinterpret_cast<char*>(&typeLen), sizeof(typeLen));
    std::string tempType(typeLen, '\0');
    in.read(&tempType[0], static_cast<std::streamsize>(typeLen));

    in.read(reinterpret_cast<char*>(&width), sizeof(width));
    in.read(reinterpret_cast<char*>(&length), sizeof(length));
    in.read(reinterpret_cast<char*>(&maxDepth), sizeof(maxDepth));

    setName(tempName);
    type = tempType;
    delete[] tempName;
}
