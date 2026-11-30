#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "bus.h"
#include "reservation.h"

static void test_add_and_get_bus(void) {
    BusManager manager;
    Bus bus = {
        .number = "B-12",
        .driver = "Alex",
        .arrival = "09:00",
        .departure = "10:00",
        .origin = "North",
        .destination = "South"
    };

    bus_manager_init(&manager);
    assert(bus_get(&manager, 1) == NULL);
    assert(bus_add(&manager, &bus));
    assert(strcmp(bus_get(&manager, 1)->number, "B-12") == 0);
    assert(bus_get(&manager, 0) == NULL);
    assert(bus_get(&manager, 2) == NULL);
}

static void test_reservations(void) {
    BusManager manager;
    Bus bus = {.number = "B-1"};
    char long_name[BUS_TEXT_LENGTH + 1];

    bus_manager_init(&manager);
    assert(bus_add(&manager, &bus));
    memset(long_name, 'x', sizeof(long_name) - 1);
    long_name[sizeof(long_name) - 1] = '\0';

    assert(!reserve_seat(&manager, 0, 1, "Sam"));
    assert(!reserve_seat(&manager, 1, 0, "Sam"));
    assert(!reserve_seat(&manager, 1, SEATS_PER_BUS + 1, "Sam"));
    assert(!reserve_seat(&manager, 1, 1, ""));
    assert(!reserve_seat(&manager, 1, 1, NULL));
    assert(!reserve_seat(&manager, 1, 1, long_name));
    assert(reserve_seat(&manager, 1, 1, "Sam"));
    assert(!reserve_seat(&manager, 1, 1, "Taylor"));
    assert(!cancel_reservation(&manager, 1, 2));
    assert(cancel_reservation(&manager, 1, 1));
    assert(reserve_seat(&manager, 1, 1, "Taylor"));
}

static void test_bus_capacity(void) {
    BusManager manager;
    Bus bus = {.number = "B-1"};

    bus_manager_init(&manager);
    for (int i = 0; i < MAX_BUSES; i++) {
        assert(bus_add(&manager, &bus));
    }
    assert(!bus_add(&manager, &bus));
    assert(manager.count == MAX_BUSES);
}

int main(void) {
    test_add_and_get_bus();
    test_reservations();
    test_bus_capacity();
    puts("All bus management tests passed.");
    return 0;
}
