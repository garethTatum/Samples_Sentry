#include "drivers/testing_leaderboard.h"
#include "utility/serial_protocol.h"

#include <stdio.h>

enum { ROWS = 4, COLUMNS = 7, DELETE_KEY = 26, SUBMIT_KEY = 27, NAME_MAX = 3 };

static char initials[NAME_MAX + 1];
static unsigned int length;
static unsigned int row;
static unsigned int column;
static uint32_t sequence;
static const char *message = "";

void Testing_leaderboard_enter(void)
{
    initials[0] = '\0';
    length = row = column = 0;
    message = "";
}

void Testing_leaderboard_handle(PS2_button_set pressed)
{
    if (PS2_button_includes(&pressed, UP)) row = (row + ROWS - 1) % ROWS;
    if (PS2_button_includes(&pressed, DOWN)) row = (row + 1) % ROWS;
    if (PS2_button_includes(&pressed, LEFT)) column = (column + COLUMNS - 1) % COLUMNS;
    if (PS2_button_includes(&pressed, RIGHT)) column = (column + 1) % COLUMNS;
    if (PS2_button_includes(&pressed, SELECT)) {
        length = 0;
        initials[0] = '\0';
        message = "";
        return;
    }

    const bool submit = PS2_button_includes(&pressed, START);
    if (!submit && !PS2_button_includes(&pressed, X)) return;

    const unsigned int key = submit ? SUBMIT_KEY : row * COLUMNS + column;
    message = "";
    if (key == DELETE_KEY) {
        if (length > 0) initials[--length] = '\0';
    } else if (key == SUBMIT_KEY) {
        if (length == 0) {
            message = "Enter at least one letter before submitting.";
            return;
        }
        char fields[24];
        int size = snprintf(fields, sizeof(fields), ",\"initials\":\"%s\"", initials);
        if (size >= 0 && (size_t)size < sizeof(fields)
            && Serial_protocol_send("leaderboard_entry", sequence + 1, fields)) {
            ++sequence;
            Testing_leaderboard_enter();
        } else {
            message = "Could not send entry. Try again.";
        }
    } else if (length < NAME_MAX) {
        initials[length++] = (char)('A' + key);
        initials[length] = '\0';
    } else {
        message = "Three letters maximum. Delete a letter or submit.";
    }
}

void Testing_leaderboard_send(void)
{
    char fields[128];
    int size = snprintf(fields, sizeof(fields),
        ",\"key\":%u,\"initials\":\"%s\",\"message\":\"%s\"",
        row * COLUMNS + column, initials, message);
    if (size >= 0 && (size_t)size < sizeof(fields)
        && Serial_protocol_send("leaderboard", sequence + 1, fields)) {
        ++sequence;
    }
}
