#include <soldier.h>
#include <constants.h>

#include <gint/display.h>

Soldier::Soldier(Team team, uint8_t x, uint8_t y) {
    // Set attributes
    this->team = team;
    this->x = x;
    this->y = y;
}

void Soldier::moveTo(uint8_t newX, uint8_t newY) {
    // If the new co-ordinates go off the board, don't move
    if (newY >= BOARD_ROWS || newX >= BOARD_COLS) {
        return;
    }

    // Set new X and Y
    this->x = newX;
    this->y = newY;
}

uint8_t Soldier::knockback(Direction dir) {
    uint8_t diff = 2; // TODO: Knockback depends on level of attacking soldier
    bool dead = false;

    // Knock back according to direction enemy soldier is attacking in
    switch (dir) {
        case NORTH: { // If enemy attacks north
            // Because unsigned integers don't allow negative numbers
            // instead check if difference is greater than y to see if
            // it would knock the soldier off the board
            if (diff > y) {
                dead = true; // Soldier will be knocked off the board and so will be dead
            }
            y -= diff; // Knock the soldier up
            break;
        }
        case EAST: {
            x += diff;
            // When knocking right/down, check if position exceeds or equals the 
            // maximum columns/rows on the board
            // if it does, the soldier is knocked off the board
            if (x >= BOARD_COLS) {
                dead = true;
            }
            break;
        }
        case SOUTH: {
            y += diff;
            if (y >= BOARD_ROWS) {
                dead = true;
            }
            break;
        }
        case WEST: {
            if (diff > x) {
                dead = true;
            }
            x -= diff;
            break;
        }
    }

    return (dead) ? 1 : 0; // If soldier died return 1, otherwise 0
}

void Soldier::draw() {
    // If military, soldier will be red, otherwise (insurgency) it will be blue
    color_t colour = (team == MILITARY) ? COLOUR_RED : COLOUR_BLUE;

    int boardStartX = DWIDTH - BOARD_TILE_SIZE*BOARD_COLS - (BOARD_TILE_SIZE / 2);
    int boardStartY = (DHEIGHT - BOARD_TILE_SIZE*BOARD_ROWS) / 2;

    // Draw the soldier as a circle in its tile
    dcircle(boardStartX + BOARD_TILE_SIZE*(x + 0.5), boardStartY + BOARD_TILE_SIZE*(y + 0.5), 0.5*BOARD_TILE_SIZE - 3, colour, C_NONE);
}
