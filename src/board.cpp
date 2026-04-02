#include <board.h>
#include <constants.h>

#include <gint/kmalloc.h>
#include <gint/display.h>

Board::Board() {
    // Allocate board space in memory
    this->board = (Soldier**) kmalloc(sizeof(Soldier*)*BOARD_COLS*BOARD_ROWS, NULL);

    // Populate board
    for (uint8_t r = 0; r < BOARD_ROWS; r++) {
        for (uint8_t c = 0; c < BOARD_COLS; c++) {
            uint8_t pos = r*BOARD_COLS + c; // Convert 2D co-ordinates to flat
            // If at the top or bottom of the board
            if (r == 0 || r == BOARD_ROWS-1) {
                // Allocate space in memory for a soldier
                board[pos] = (Soldier*) kmalloc(sizeof(Soldier), NULL);

                // Place a soldier on the board at the position, military if top and insurgency if bottom
                board[pos] = new Soldier(((r == 0) ? MILITARY : INSURGENCY), c, r);
            } else {
                board[pos] = nullptr; // All other spaces on the board are not occupied by a soldier, and thus set to nullptr
            }
        }
    }
}

Board* Board::getInstance() {
    // If instance has not been created
    if (instance == nullptr) {
        // Create it
        instance = (Board*) kmalloc(sizeof(Board), NULL);
        instance = new Board();
    }

    return instance;
}

void Board::draw() {
    // Calculate the co-ordinates for where the board starts
    int boardStartX = DWIDTH - BOARD_TILE_SIZE*BOARD_COLS - (BOARD_TILE_SIZE / 2);
    int boardStartY = (DHEIGHT - BOARD_TILE_SIZE*BOARD_ROWS) / 2;

    for (uint8_t r = 0; r < BOARD_ROWS; r++) {
        for (uint8_t c = 0; c < BOARD_COLS; c++) {

            // Draw an outline rectangle by drawing a black rectangle and placing a white one (same as background) inside
            drect(boardStartX + BOARD_TILE_SIZE*c, boardStartY + BOARD_TILE_SIZE*r, 
                boardStartX + BOARD_TILE_SIZE*(c+1), boardStartY + BOARD_TILE_SIZE*(r+1), C_BLACK);
        
            drect(boardStartX + BOARD_TILE_SIZE*c + 2, boardStartY + BOARD_TILE_SIZE*r + 2, 
                boardStartX + BOARD_TILE_SIZE*(c+1) - 2, boardStartY + BOARD_TILE_SIZE*(r+1) - 2, C_WHITE);
        
            uint8_t pos = r*BOARD_COLS + c; // Convert 2D to flat to access pointer

            Soldier *soldier = board[pos];

            // If a soldier is found at this tile
            if (soldier != nullptr) {
                soldier->draw(); // Draw the soldier
            }

        }
    }
}
