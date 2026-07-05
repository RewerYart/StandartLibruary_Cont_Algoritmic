#include "ConsoleUI.h"
#include "Dealership.h"

int main()
{
    Dealership dealership("cars.txt");
    dealership.load();

    ConsoleUI ui(dealership);
    ui.run();

    return 0;
}
