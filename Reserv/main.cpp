#include "Menu.h"
#include <iostream>
#include <windows.h>

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    Menu menu;
    menu.run();
    return 0;
}
