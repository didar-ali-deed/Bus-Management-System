#include "bus.h"

#include <stdio.h>
#include <string.h>

void bus_manager_init(BusManager *manager) {
    memset(manager, 0, sizeof(*manager));
}

bool bus_add(BusManager *manager, const Bus *bus) {
    if (manager->count >= MAX_BUSES) {
        return false;
    }

    manager->buses[manager->count] = *bus;
    memset(manager->buses[manager->count].seat_owners, 0,
           sizeof(manager->buses[manager->count].seat_owners));
    manager->count++;
    return true;
}

const Bus *bus_get(const BusManager *manager, int bus_number) {
    if (bus_number < 1 || (size_t)bus_number > manager->count) {
        return NULL;
    }

    return &manager->buses[bus_number - 1];
}

void bus_list(const BusManager *manager) {
    if (manager->count == 0) {
        puts("No buses have been added yet.");
        return;
    }

    puts("\nAvailable buses:");
    for (size_t i = 0; i < manager->count; i++) {
        const Bus *bus = &manager->buses[i];
        printf("%zu. Bus %s | %s to %s | Driver: %s"
               " | Arrival: %s | Departure: %s\n",
               i + 1, bus->number, bus->origin, bus->destination,
               bus->driver, bus->arrival, bus->departure);
    }
}
