#ifndef BUS_H
#define BUS_H

#include <stdbool.h>
#include <stddef.h>

#define MAX_BUSES 10
#define SEATS_PER_BUS 32

#define BUS_NUMBER_LENGTH 20
#define BUS_TEXT_LENGTH 50
#define BUS_TIME_LENGTH 10

typedef struct {
    char number[BUS_NUMBER_LENGTH];
    char driver[BUS_TEXT_LENGTH];
    char arrival[BUS_TIME_LENGTH];
    char departure[BUS_TIME_LENGTH];
    char origin[BUS_TEXT_LENGTH];
    char destination[BUS_TEXT_LENGTH];
    char seat_owners[SEATS_PER_BUS][BUS_TEXT_LENGTH];
} Bus;

typedef struct {
    Bus buses[MAX_BUSES];
    size_t count;
} BusManager;

void bus_manager_init(BusManager *manager);
bool bus_add(BusManager *manager, const Bus *bus);
const Bus *bus_get(const BusManager *manager, int bus_number);
void bus_list(const BusManager *manager);

#endif
