#include <iostream>
#include <random>
#include <pthread.h>
#include <semaphore.h>

#include "helpers.hpp"
#include "Warehouse.hpp"
#include "Truck.hpp"

// declaring global parameters
Helpers::Params parameters;

// creating generators for random start capacity, truck actions and cargo
std::random_device rd;
std::mt19937 generator(rd());
// mutex for global mt19937 generator
pthread_mutex_t generator_mutex = PTHREAD_MUTEX_INITIALIZER;


// truck does demanded amount of actions
void* truckDoRandomKJobs(void *truck_ptr)
{
    const auto truck = static_cast<Truck *>(truck_ptr);

    {
        int action;
        int cargo;

        // truck action and cargo distributions
        std::uniform_int_distribution<int> truck_action_distribution(0, 1);
        std::uniform_int_distribution<int> truck_cargo_distribution(0, 100);

        // do K random jobs with random cargo parameter
        for (int i = 0; i < parameters.k; i++) {

            // locking generator mutex during action and cargo variables generation
            pthread_mutex_lock(&generator_mutex);
            action = truck_action_distribution(generator);
            cargo = truck_cargo_distribution(generator);
            pthread_mutex_unlock(&generator_mutex);

            // action == 0 -> load, action == 1 -> unload
            action == 0 ? truck->load(cargo) : truck->unload(cargo);
            Helpers::syncPrintTruckJob(action, cargo);
        }
    }

    return (void *)nullptr;
}

int main()
{
    // getting input data
    parameters = Helpers::getNMKValues();

    // warehouse capacity distribution
    std::uniform_int_distribution<int> capacity_distribution(0, 1000);
    // creating and initializing warehouse
    pthread_mutex_lock(&generator_mutex);
    int current_capacity = capacity_distribution(generator);
    pthread_mutex_unlock(&generator_mutex);
    Warehouse warehouse(current_capacity, parameters.n);

    // dump of warehouse before any jobs
    Helpers::WarehouseDump warehouse_dump = Helpers::dumpWarehouseData(warehouse);
    std::cout << "Start warehouse capacity: " << warehouse_dump.current_capacity << "\n";
    std::cout << "Available docks at start (should be equal to N = " << parameters.n << "): " << warehouse_dump.available_docks << "\n";
    std::cout << "---------------------------------------------------\n";

    // creating and initializing M trucks
    std::vector<Truck> trucks;
    trucks.reserve(parameters.m);
    for (int i = 0; i < parameters.m; i++) {
        trucks.emplace_back(warehouse);
    }

    // creating and initializing M threads and assigning function that does K truck jobs in each
    std::vector<pthread_t> threads;
    threads.reserve(parameters.m);
    for (int i = 0; i < parameters.m; i++) {
        pthread_t thread_id;
        int res = pthread_create(&thread_id, nullptr, truckDoRandomKJobs, &trucks[i]);
        if (res != 0) {
            std::cout << "Failed to assign jobs for truck №" << i << "\nAborting...\n";
            exit(EXIT_FAILURE);
        }
        threads.push_back(thread_id);
    }

    // waiting for trucks to finish their jobs
    for (auto thread : threads) {
        pthread_join(thread, nullptr);
    }

    // dump of warehouse after all jobs
    warehouse_dump = Helpers::dumpWarehouseData(warehouse);
    std::cout << "---------------------------------------------------\n";
    std::cout << "Successfully finished all pogruzochno-razgruzochnie rabot'i\n";
    std::cout << "Final warehouse capacity: " << warehouse_dump.current_capacity << "\n";
    std::cout << "Available docks at end (should be equal to N = " << parameters.n << "): " << warehouse_dump.available_docks << "\n";

    return 0;
}