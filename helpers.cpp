#include <iostream>
#include <syncstream>

#include "Warehouse.hpp"
#include "helpers.hpp"


Helpers::Params Helpers::getNMKValues()
{
    Helpers::Params parameters;

    std::cout << "N: \nM: \nK: \n";
    std::cout << "\033[3A"; // magic numbers for carriage movement
    std::cout << "\033[3C";
    std::cin >> parameters.n;
    std::cout << "\033[3C";
    std::cin >> parameters.k;
    std::cout << "\033[3C";
    std::cin >> parameters.m;
    std::cout << std::endl;

    return parameters;
}

Helpers::WarehouseDump Helpers::dumpWarehouseData(Warehouse& warehouse)
{
    WarehouseDump result;

    result.available_docks = warehouse.getAvailableDocks();
    result.current_capacity = warehouse.getCurrentCapacity();

    return result;
}

void Helpers::syncPrintWarehouseDump(Helpers::WarehouseDump warehouse_dump)
{
    std::osyncstream(std::cout) << "Capacity: " << warehouse_dump.current_capacity << "\nAvailable docks: " << warehouse_dump.available_docks << "\n";
}

void Helpers::syncPrintTruckJob(int action, int cargo)
{
    std::string actionStr;
    action == 0 ? actionStr = "load job" : actionStr = "unload job";
    std::osyncstream(std::cout)  << "Truck does " << actionStr << " with " << cargo << " cargo\n";
}