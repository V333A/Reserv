#ifndef MENU_H
#define MENU_H

#include "ReservoirArray.h"

class Menu {
private:
    ReservoirArray reservoirs;

    Reservoir inputReservoir() const;
    void compareReservoirs() const;
    void copyReservoir();

public:
    void run();
};

#endif
