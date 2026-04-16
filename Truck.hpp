#ifndef TRUCK_HPP
#define TRUCK_HPP

#include "Warehouse.hpp"


class Truck
{
public:
    explicit Truck(Warehouse& warehouse);

    // loads cargo to warehouse
    void load(int A);
    // unloads cargo from warehouse
    void unload(int A);
    // returns trucks warehouse
    Warehouse& getWarehouse();
private:
    Warehouse& warehouse;
};


#endif // TRUCK_HPP