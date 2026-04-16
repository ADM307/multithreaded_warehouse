#include "Warehouse.hpp"

Warehouse::Warehouse(int capacity, int dockAmount) :
    current_capacity(capacity)
{
    pthread_mutex_init(&this->current_capacity_mutex, nullptr); // mutex initialization
    sem_init(&docks_available, 0, dockAmount); // semaphore initialization
};

Warehouse::~Warehouse()
{
    // clearing mutex and semaphore variables
    pthread_mutex_destroy(&this->current_capacity_mutex);
    sem_destroy(&docks_available);
}

int Warehouse::getCurrentCapacity()
{
    pthread_mutex_lock(&this->current_capacity_mutex);
    int res = this->current_capacity;
    pthread_mutex_unlock(&this->current_capacity_mutex);
    return res;
}

void Warehouse::setCapacity(int capacity)
{
    pthread_mutex_lock(&this->current_capacity_mutex);
    this->current_capacity = capacity;
    pthread_mutex_unlock(&this->current_capacity_mutex);
}

int Warehouse::getAvailableDocks()
{
    int availableDocks;
    sem_getvalue(&this->docks_available, &availableDocks);
    return availableDocks;
}

void Warehouse::occupyDock()
{
    sem_wait(&this->docks_available); // decreases number of available docks
}

void Warehouse::releaseDock()
{
    sem_post(&this->docks_available); // increases number of available docks
}

void Warehouse::loadFromTruck(int A)
{
    pthread_mutex_lock(&this->current_capacity_mutex);
    if (current_capacity + A <= CAPACITY_MAX) {
        current_capacity += A;
    }
    pthread_mutex_unlock(&this->current_capacity_mutex);
}

void Warehouse::unloadToTruck(int A)
{
    pthread_mutex_lock(&this->current_capacity_mutex);
    if (current_capacity >= A) {
        current_capacity -= A;
    }
    pthread_mutex_unlock(&this->current_capacity_mutex);
}