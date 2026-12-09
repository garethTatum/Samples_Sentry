#include "drivers/testing_leaderboard.h"
#include "utility/serial_protocol.h"

#include <stdio.h>
#include <stdlib.h>

typedef enum { BROWSE, ENTER_SCORE, ENTER_NAME } Leaderboard_phase;
enum { GAME_COUNT = 3, SCORE_DIGITS = 4, NAME_LENGTH = 3 };

static Leaderboard_phase phase;
static unsigned int game = 1;
static unsigned int key;
static unsigned int score;
static char input[SCORE_DIGITS + 1];
static unsigned int length;
static uint32_t sequence;
static const char *message = "";

static void begin_phase(Leaderboard_phase next)
{
    phase = next;
    input[0] = '\0';
    key = length = 0;
    message = "";
}

void Testing_leaderboard_enter(void)
{
    game = 1;
    begin_phase(BROWSE);
}

void Testing_leaderboard_finish_game(unsigned int game_number)
{
    game = game_number;
    score = 0;
    begin_phase(game == 2 ? ENTER_NAME : ENTER_SCORE);
}

void Testing_leaderboard_handle(PS2_button_set pressed)
{
    if (phase == BROWSE) {
        if (PS2_button_includes(&pressed, L1)) game = game == 1 ? GAME_COUNT : game - 1;
        if (PS2_button_includes(&pressed, R1)) game = game == GAME_COUNT ? 1 : game + 1;
        return;
    }

    const bool numeric = phase == ENTER_SCORE;
    const unsigned int columns = numeric ? 4 : 7;
    const unsigned int rows = numeric ? 3 : 4;
    const unsigned int submit_key = columns * rows - 1;
    const unsigned int delete_key = submit_key - 1;
    unsigned int row = key / columns;
    unsigned int column = key % columns;
    if (PS2_button_includes(&pressed, UP)) row = (row + rows - 1) % rows;
    if (PS2_button_includes(&pressed, DOWN)) row = (row + 1) % rows;
    if (PS2_button_includes(&pressed, LEFT)) column = (column + columns - 1) % columns;
    if (PS2_button_includes(&pressed, RIGHT)) column = (column + 1) % columns;
    key = row * columns + column;

    if (PS2_button_includes(&pressed, SELECT)) {
        input[0] = '\0';
        length = 0;
        message = "";
        return;
    }
    const bool submit = PS2_button_includes(&pressed, START);
    if (!submit && !PS2_button_includes(&pressed, X)) return;

    const unsigned int selected = submit ? submit_key : key;
    message = "";
    if (selected == delete_key) {
        if (length > 0) input[--length] = '\0';
    } else if (selected == submit_key) {
        if (numeric && length == 0) {
            message = "Enter a score, including zero.";
        } else if (numeric) {
            score = (unsigned int)strtoul(input, NULL, 10);
            begin_phase(ENTER_NAME);
        } else if (length != NAME_LENGTH) {
            message = "Enter three letters.";
        } else {
            char fields[64];
            int size = game == 2
                ? snprintf(fields, sizeof(fields), ",\"game\":2,\"initials\":\"%s\"", input)
                : snprintf(fields, sizeof(fields), ",\"game\":%u,\"initials\":\"%s\",\"score\":%u", game, input, score);
            if (size >= 0 && (size_t)size < sizeof(fields)
                && Serial_protocol_send("leaderboard_entry", sequence + 1, fields)) {
                ++sequence;
                begin_phase(BROWSE);
            } else {
                message = "Could not send score. Try again.";
            }
        }
    } else if (length < (numeric ? SCORE_DIGITS : NAME_LENGTH)) {
        input[length++] = (char)((numeric ? '0' : 'A') + selected);
        input[length] = '\0';
    } else {
        message = numeric ? "Four digits maximum." : "Three letters maximum.";
    }
}

void Testing_leaderboard_send(void)
{
    const char *state = phase == ENTER_SCORE ? "score" : phase == ENTER_NAME ? "name" : "browse";
    char fields[144];
    int size = snprintf(fields, sizeof(fields),
        ",\"game\":%u,\"phase\":\"%s\",\"key\":%u,\"input\":\"%s\",\"score\":%u,\"message\":\"%s\"",
        game, state, key, input, score, message);
    if (size >= 0 && (size_t)size < sizeof(fields)
        && Serial_protocol_send("leaderboard", sequence + 1, fields)) {
        ++sequence;
    }
}
