#include "Menu.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>


Reservoir Menu::inputReservoir() const {
    std::string name;
    std::string type;
    double width = 0;
    double length = 0;
    double depth = 0;

    std::cout << "Введіть назву: ";
    std::getline(std::cin >> std::ws, name);

    std::cout << "Введіть тип (море, басейн, ставок тощо): ";
    std::getline(std::cin, type);

    std::cout << "Введіть ширину: ";
    std::cin >> width;
    std::cout << "Введіть довжину: ";
    std::cin >> length;
    std::cout << "Введіть максимальну глибину: ";
    std::cin >> depth;

    return Reservoir(name.c_str(), type, width, length, depth);
}

void Menu::compareReservoirs() const {
    if (reservoirs.getSize() < 2) {
        std::cout << "Для порівняння потрібно щонайменше 2 водойми.\n\n";
        return;
    }

    int first = 0;
    int second = 0;
    std::cout << "Введіть номер першої водойми: ";
    std::cin >> first;
    std::cout << "Введіть номер другої водойми: ";
    std::cin >> second;

    --first;
    --second;

    try {
        const Reservoir& a = reservoirs[first];
        const Reservoir& b = reservoirs[second];

        std::cout << "Однаковий тип: " << (a.isSameType(b) ? "так" : "ні") << '\n';
        if (a.isSameType(b)) {
            int cmp = a.compareSurfaceArea(b);
            if (cmp < 0) {
                std::cout << "Площа першої водойми менша.\n\n";
            }
            else if (cmp > 0) {
                std::cout << "Площа першої водойми більша.\n\n";
            }
            else {
                std::cout << "Площі однакові.\n\n";
            }
        }
        else {
            std::cout << "Порівняння площі неможливе, бо типи різні.\n\n";
        }
    }
    catch (const std::exception& ex) {
        std::cout << "Помилка: " << ex.what() << "\n\n";
    }
}

void Menu::copyReservoir() {
    if (reservoirs.isEmpty()) {
        std::cout << "Немає жодної водойми для копіювання.\n\n";
        return;
    }

    int index = 0;
    std::cout << "Введіть номер водойми для копіювання: ";
    std::cin >> index;
    --index;

    try {
        Reservoir copy = reservoirs[index].clone();
        reservoirs.add(copy);
        std::cout << "Водойму скопійовано та додано в масив.\n\n";
    }
    catch (const std::exception& ex) {
        std::cout << "Помилка: " << ex.what() << "\n\n";
    }
}

void Menu::run() {
    int choice = -1;

    do {
        std::cout << "========== МЕНЮ ==========" << '\n'
            << "1. Додати водойму" << '\n'
            << "2. Видалити водойму" << '\n'
            << "3. Показати всі водойми" << '\n'
            << "4. Порівняти дві водойми" << '\n'
            << "5. Скопіювати водойму" << '\n'
            << "6. Зберегти в текстовий файл" << '\n'
            << "7. Завантажити з текстового файлу" << '\n'
            << "8. Зберегти в бінарний файл" << '\n'
            << "9. Завантажити з бінарного файлу" << '\n'
            << "0. Вихід" << '\n'
            << "Ваш вибір: ";
        std::cin >> choice;

        switch (choice) {
        case 1: {
            Reservoir reservoir = inputReservoir();
            reservoirs.add(reservoir);
            std::cout << "Водойму додано.\n\n";
            break;
        }
        case 2: {
            if (reservoirs.isEmpty()) {
                std::cout << "Масив порожній.\n\n";
                break;
            }
            int index = 0;
            std::cout << "Введіть номер водойми для видалення: ";
            std::cin >> index;
            if (reservoirs.removeAt(index - 1)) {
                std::cout << "Водойму видалено.\n\n";
            }
            else {
                std::cout << "Невірний номер.\n\n";
            }
            break;
        }
        case 3:
            reservoirs.printAll();
            break;
        case 4:
            compareReservoirs();
            break;
        case 5:
            copyReservoir();
            break;
        case 6: {
            std::string filename;
            std::cout << "Введіть назву текстового файлу: ";
            std::getline(std::cin >> std::ws, filename);
            std::cout << (reservoirs.saveToTextFile(filename) ? "Збережено.\n\n" : "Не вдалося зберегти.\n\n");
            break;
        }
        case 7: {
            std::string filename;
            std::cout << "Введіть назву текстового файлу: ";
            std::getline(std::cin >> std::ws, filename);
            std::cout << (reservoirs.loadFromTextFile(filename) ? "Завантажено.\n\n" : "Не вдалося завантажити.\n\n");
            break;
        }
        case 8: {
            std::string filename;
            std::cout << "Введіть назву бінарного файлу: ";
            std::getline(std::cin >> std::ws, filename);
            std::cout << (reservoirs.saveToBinaryFile(filename) ? "Збережено.\n\n" : "Не вдалося зберегти.\n\n");
            break;
        }
        case 9: {
            std::string filename;
            std::cout << "Введіть назву бінарного файлу: ";
            std::getline(std::cin >> std::ws, filename);
            std::cout << (reservoirs.loadFromBinaryFile(filename) ? "Завантажено.\n\n" : "Не вдалося завантажити.\n\n");
            break;
        }
        case 0:
            std::cout << "Завершення роботи.\n";
            break;
        default:
            std::cout << "Невірний пункт меню.\n\n";
            break;
        }

        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Помилка вводу. Спробуйте ще раз.\n\n";
        }
    } while (choice != 0);
}