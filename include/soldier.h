#ifndef SOLDIER_H
#define SOLDIER_H

#include <types.h>
#include <cstdint>

class Soldier {
    public:
        /* constructor()
        
           Creates a soldier on the given team and co-ordinates.

           @team    Team soldier will be on
           @x @y    Position on the board
        */
        Soldier(Team team, uint8_t x, uint8_t y);

        // Movement functions

        /* moveTo()
    
           Moves a soldier to a given position on the board. 

           If new X and Y go off the board (above BOARD_ROWS/COLS) then
           the soldier will not be moved. It is not possible for a soldier
           to kill itself. However, the frontend should make sure the 
           player is unable to move the soldier off-board in the first
           place, so this is just a precaution to avoid memory errors.

           @newX @newY  Position on the board to move to
        */
        void moveTo(uint8_t newX, uint8_t newY);

        /* knockback()
        
           Knocks the soldier back in a given direction. This is done by 
           an enemy soldier.

           If the direction is north, the player will be knocked up a
           certain number of tiles. If the direction is east, the
           player will be knocked to the right; south knocked down, and
           west knocked left.

           I plan for the number of tiles to depend on the level of the 
           attacking soldier (the enemy). This will hopefully be implemented 
           at the same time as levels.

           If the soldier is knocked off the board, they will die. This is for
           the game to handle.

           @dir     Direction the enemy is attacking in

           Returns 0 if the soldier survived, 1 if it died
        */
        uint8_t knockback(Direction dir);

        // Game functions

        /* draw()
        
           Draw the soldier on the screen as a red (military) or blue 
           (insurgency) circle.
        */
        void draw();

    private:
        // Attributes
        Team team;
        uint8_t x;
        uint8_t y;

        uint8_t health = 10;

        // Class variables
        inline static uint8_t MAX_HEALTH = 10;
};

#endif
