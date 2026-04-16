#include "Truck.hpp"
#include "helpers.hpp"

Truck::Truck(Warehouse &warehouse) :
    warehouse(warehouse)
{}

void Truck::load(int A)
{
    this->warehouse.occupyDock(); // implied sem_t variable decrease
    this->warehouse.loadFromTruck(A); // atomic operation on warehouse capacity
    this->warehouse.releaseDock(); // implied sem_t variable increase
}

void Truck::unload(int A)
{
    this->warehouse.occupyDock(); // implied sem_t variable decrease
    this->warehouse.unloadToTruck(A); // atomic operation on warehouse capacity
    this->warehouse.releaseDock(); // implied sem_t variable increase
}

Warehouse& Truck::getWarehouse()
{
    return this->warehouse;
}
