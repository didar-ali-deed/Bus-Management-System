#ifndef RESERVATION_H
#define RESERVATION_H

#include <stdbool.h>

#include "bus.h"

bool reserve_seat(BusManager *manager, int bus_number, int seat_number,
                  const char *passenger_name);
bool cancel_reservation(BusManager *manager, int bus_number, int seat_number);
void show_seats(const Bus *bus);

#endif
