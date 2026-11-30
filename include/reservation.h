#ifndef RESERVATION_H
#define RESERVATION_H

#include <pthread.h>

extern pthread_mutex_t mutex;

void book_seat(int busIndex, int seatNumber, const char *name);
void cancel_seat(int busIndex, int seatNumber);

#endif // RESERVATION_H
