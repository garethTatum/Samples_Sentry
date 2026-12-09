#ifndef DRIVERS_TESTING_LEADERBOARD_H
#define DRIVERS_TESTING_LEADERBOARD_H

#include "devices/ps2/ps2_buttons.h"

void Testing_leaderboard_enter(void);
void Testing_leaderboard_finish_game(unsigned int game_number);
void Testing_leaderboard_handle(PS2_button_set pressed);
void Testing_leaderboard_send(void);

#endif
