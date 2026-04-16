#ifndef HELPERS_HPP
#define HELPERS_HPP

#include "Warehouse.hpp"


namespace Helpers
{

struct Params
{
    int n; // docks amount
    int m; // trucks amount
    int k; // demand operations per truck
};

struct WarehouseDump
{
    int current_capacity;
    int available_docks;
};

// gets N, M and K values from stdin, returns them packed into struct
Params getNMKValues();
// returns warehouse data dump
WarehouseDump dumpWarehouseData(Warehouse& warehouse);
// prints warehouse dump to synchronized output stream
void syncPrintWarehouseDump(WarehouseDump);
// prints truck job report to synchronized output stream
void syncPrintTruckJob(int action, int cargo);

} // namespace Helpers


#endif // HELPERS_HPP