#include "menu.h"

#include <stdio.h>

#include "auth.h"
#include "bus.h"
#include "input.h"
#include "reservation.h"

static bool add_bus(BusManager *manager) {
    Bus bus = {0};

    puts("\nAdd a bus");
    if (!read_text("Bus number: ", bus.number, sizeof(bus.number)) ||
        !read_text("Driver name: ", bus.driver, sizeof(bus.driver)) ||
        !read_text("Arrival time: ", bus.arrival, sizeof(bus.arrival)) ||
        !read_text("Departure time: ", bus.departure, sizeof(bus.departure)) ||
        !read_text("Starting location: ", bus.origin, sizeof(bus.origin)) ||
        !read_text("Destination: ", bus.destination, sizeof(bus.destination))) {
        return false;
    }

    if (!bus_add(manager, &bus)) {
        puts("The bus list is full. Remove a bus before adding another.");
        return true;
    }

    puts("Bus added successfully.");
    return true;
}

static bool book_seat(BusManager *manager) {
    char passenger_name[BUS_TEXT_LENGTH];
    int bus_number;
    int seat_number;

    bus_list(manager);
    if (manager->count == 0) {
        return true;
    }
    if (!read_integer("Choose a bus number: ", 1, (int)manager->count,
                      &bus_number) ||
        !read_integer("Choose a seat number (1-32): ", 1, SEATS_PER_BUS,
                      &seat_number) ||
        !read_text("Passenger name: ", passenger_name,
                   sizeof(passenger_name))) {
        return false;
    }

    if (reserve_seat(manager, bus_number, seat_number, passenger_name)) {
        printf("Seat %d on bus %d is reserved for %s.\n",
               seat_number, bus_number, passenger_name);
    } else {
        puts("That seat is already reserved.");
    }
    return true;
}

static bool cancel_seat(BusManager *manager) {
    int bus_number;
    int seat_number;

    bus_list(manager);
    if (manager->count == 0) {
        return true;
    }
    if (!read_integer("Choose a bus number: ", 1, (int)manager->count,
                      &bus_number) ||
        !read_integer("Choose a seat number (1-32): ", 1, SEATS_PER_BUS,
                      &seat_number)) {
        return false;
    }

    if (cancel_reservation(manager, bus_number, seat_number)) {
        printf("Seat %d on bus %d is now available.\n",
               seat_number, bus_number);
    } else {
        puts("That seat does not have a reservation.");
    }
    return true;
}

void run_app(void) {
    BusManager manager;
    bool staff_logged_in = false;
    int choice;

    bus_manager_init(&manager);
    puts("Welcome to the Bus Management System.");

    for (;;) {
        puts("\nMain menu");
        printf("1. %s\n", staff_logged_in ? "Staff logout" : "Staff login");
        puts("2. View buses and seats");
        puts("3. Add a bus (staff only)");
        puts("4. Book a seat");
        puts("5. Cancel a reservation");
        puts("6. Exit");

        if (!read_integer("Choose an option: ", 1, 6, &choice)) {
            puts("\nGoodbye.");
            return;
        }

        switch (choice) {
        case 1:
            if (staff_logged_in) {
                staff_logged_in = false;
                puts("You are now logged out.");
            } else {
                staff_logged_in = check_authorization();
            }
            break;
        case 2:
            bus_list(&manager);
            if (manager.count > 0) {
                int bus_number;
                if (!read_integer("View seats for bus (0 to return): ",
                                  0, (int)manager.count, &bus_number)) {
                    puts("\nGoodbye.");
                    return;
                }
                if (bus_number > 0) {
                    show_seats(bus_get(&manager, bus_number));
                }
            }
            break;
        case 3:
            if (!staff_logged_in) {
                puts("Please log in as staff before adding a bus.");
                break;
            }
            if (!add_bus(&manager)) {
                puts("\nGoodbye.");
                return;
            }
            break;
        case 4:
            if (!book_seat(&manager)) {
                puts("\nGoodbye.");
                return;
            }
            break;
        case 5:
            if (!cancel_seat(&manager)) {
                puts("\nGoodbye.");
                return;
            }
            break;
        case 6:
            puts("Goodbye.");
            return;
        }
    }
}
