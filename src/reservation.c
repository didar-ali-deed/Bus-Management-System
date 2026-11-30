#include "reservation.h"

#include <stdio.h>
#include <string.h>

bool reserve_seat(BusManager *manager, int bus_number, int seat_number,
                  const char *passenger_name) {
    const Bus *selected_bus = bus_get(manager, bus_number);
    if (selected_bus == NULL || seat_number < 1 ||
        seat_number > SEATS_PER_BUS || passenger_name == NULL ||
        passenger_name[0] == '\0' ||
        strlen(passenger_name) >= BUS_TEXT_LENGTH) {
        return false;
    }

    Bus *bus = &manager->buses[bus_number - 1];
    char *seat_owner = bus->seat_owners[seat_number - 1];
    if (seat_owner[0] != '\0') {
        return false;
    }

    strcpy(seat_owner, passenger_name);
    return true;
}

bool cancel_reservation(BusManager *manager, int bus_number, int seat_number) {
    const Bus *selected_bus = bus_get(manager, bus_number);
    if (selected_bus == NULL || seat_number < 1 ||
        seat_number > SEATS_PER_BUS) {
        return false;
    }

    char *seat_owner = manager->buses[bus_number - 1].seat_owners[seat_number - 1];
    if (seat_owner[0] == '\0') {
        return false;
    }

    seat_owner[0] = '\0';
    return true;
}

void show_seats(const Bus *bus) {
    if (bus == NULL) {
        puts("That bus number is not available.");
        return;
    }

    printf("\nSeat map for bus %s (X = reserved, O = available):\n",
           bus->number);
    for (int seat = 1; seat <= SEATS_PER_BUS; seat++) {
        printf("%2d:%c  ", seat,
               bus->seat_owners[seat - 1][0] == '\0' ? 'O' : 'X');
        if (seat % 4 == 0) {
            putchar('\n');
        }
    }
}
