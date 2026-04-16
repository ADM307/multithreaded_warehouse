#ifndef WAREHOUSE_HPP
#define WAREHOUSE_HPP

#include <semaphore.h>
#include <pthread.h>


class Warehouse
{
public:
    static constexpr int CAPACITY_MAX = 1000;

    explicit Warehouse(int capacity, int dockAmount);
     ~Warehouse();

    // returns current warehouse capacity
    int getCurrentCapacity();
    // sets current warehouse capacity
    void setCapacity(int capacity);
    // return currently available docks
    int getAvailableDocks();
    // occupies dock for work
    void occupyDock();
    // releases dock from work
    void releaseDock();
    // loads cargo from truck
    void loadFromTruck(int A);
    // unloads cargo to truck
    void unloadToTruck(int A);
private:
    int current_capacity;
    pthread_mutex_t current_capacity_mutex;
    sem_t docks_available;
};


#endif // WAREHOUSE_HPP