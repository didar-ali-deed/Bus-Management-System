#include "auth.h"

#include <stdio.h>
#include <string.h>

#include "input.h"

bool check_authorization(void) {
    static const char *const usernames[] = {"Didar", "Maaz", "Maimoona"};
    static const char *const passwords[] = {"2007", "2037", "2094"};
    char username[20];
    char password[20];
    const size_t staff_count = sizeof(usernames) / sizeof(usernames[0]);

    if (!read_text("Staff username: ", username, sizeof(username)) ||
        !read_text("Staff password: ", password, sizeof(password))) {
        return false;
    }

    for (size_t i = 0; i < staff_count; i++) {
        if (strcmp(username, usernames[i]) == 0 &&
            strcmp(password, passwords[i]) == 0) {
            printf("Welcome, %s.\n", username);
            return true;
        }
    }

    printf("Login failed. Check your username and password.\n");
    return false;
}
