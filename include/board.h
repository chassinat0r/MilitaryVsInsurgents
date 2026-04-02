#ifndef BOARD_H
#define BOARD_H

#include <soldier.h>

class Board {
    public:
        // Static functions

        /* getInstance(): Get the board 

           Board is a singleton class so there can only be one instance
           at a given time.

           This static function allows the board to be retrieved anywhere 
           within the game.
        */
        static Board *getInstance();

        // Game functions

        /* draw(): Draw the board
        
           Draw the board on the screen including all soldiers on the board.
        */
        void draw();

    private:
        /* constructor(): Create a new board
        
           Allocates memory for the board and its soldiers. Places a soldier
           for both players for every column. Military soldiers are placed at
           the top (y = 0) and insurgency soldiers at the bottom 
           (y = BOARD_ROWS - 1).

           Any tile not occupied by a soldier is set to nullptr.
        */
        Board();
        
        // Attributes
        Soldier **board = nullptr;

        // Class variables 
        inline static Board *instance = nullptr;

};

#endif
