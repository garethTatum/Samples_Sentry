#include "drivers/testing_leaderboard.h"
#include "utility/serial_protocol.h"

#include <stdio.h>
#include <string.h>

enum { ROWS = 4, COLUMNS = 7, DELETE_KEY = 26, SUBMIT_KEY = 27, NAME_MAX = 3, CAPACITY = 16 };

static char entries[CAPACITY][NAME_MAX + 1];
static char initials[NAME_MAX + 1];
static unsigned int count;
static unsigned int length;
static unsigned int row;
static unsigned int column;
static uint32_t score;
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
        if (count < CAPACITY) ++count;
        memmove(entries + 1, entries, (count - 1) * sizeof(entries[0]));
        memcpy(entries[0], initials, length + 1);
        ++score;
        Testing_leaderboard_enter();
        message = "Score saved.";
    } else if (length < NAME_MAX) {
        initials[length++] = (char)('A' + key);
        initials[length] = '\0';
    } else {
        message = "Three letters maximum. Delete a letter or submit.";
    }
}

void Testing_leaderboard_send(void)
{
    char names[CAPACITY * 6 + 1] = "";
    size_t used = 0;
    for (unsigned int i = 0; i < count; ++i) {
        int size = snprintf(names + used, sizeof(names) - used, "%s\"%s\"", i ? "," : "", entries[i]);
        if (size < 0 || (size_t)size >= sizeof(names) - used) return;
        used += (size_t)size;
    }

    char fields[248];
    int size = snprintf(fields, sizeof(fields),
        ",\"key\":%u,\"initials\":\"%s\",\"score\":%lu,\"entries\":[%s],\"message\":\"%s\"",
        row * COLUMNS + column, initials, (unsigned long)score, names, message);
    if (size >= 0 && (size_t)size < sizeof(fields)
        && Serial_protocol_send("leaderboard", sequence + 1, fields)) {
        ++sequence;
    }
}
