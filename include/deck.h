#ifndef DECK_H
#define DECK_H

#include <types.h>
#include <cstdint>

class Deck {
    public:
        /* constructor()
    
           Create a new deck.

           Allocates memory for the pile and hand. Sets the pile capacity to
           the default. Capacity will grow when needed.
        */
        Deck();

        /* addCard()
        
           Add a card to the pile. 

           If the pile has reached its maximum capacity, reallocate it in memory 
           to be double the previous size.

           @card    Card to add to pile
        */
        void addCard(Card card);

        // HAND

        /* drawHand()
        
           Bit confusing as draw also means drawing to the screen. Takes the 
           first HAND_CAPACITY cards in the pile and moves them to the hand, moving 
           the remaining cards in the pile HAND_CAPACITY to the left.

           For example, if HAND_CAPACITY = 4, cards 0, 1, 2, and 3 will be moved to
           the hand, and card 4 will become the new card 0, card 5 the new card 1, and
           so on.
        */
        void drawHand();

        /* showHand()
        
           Display via text the cards in the player's hand.
           
           Uses a > sign to denote which is currently selected. For example, if card 1
           (second card) is selected:

             Punch
           > Shield
             Move
             First Aid
        */
        void showHand();

        /* discardHand()

           Put the cards in the player's hand in the back of the pile, starting with
           the first.

        */
        void discardHand();

        // NAVIGATION

        /* moveUpHand()

           Move up the selection of a card in the player's hand.

           Since cards are displayed in ascending order of index in the hand (card 0
           at the top, card 1 below, and so on) this means decrementing the position.

           If the player attempts to move up when the top card (card 0) is selected,
           wrap around and go to HAND_CAPACITY - 1 (the last ands bottommost card).
        */
        void moveUpHand();

        /* moveDownHand()

           Move down the selection of a card in the player's hand.

           This means incrementing the position.

           If the player attempts to move down when the bottom card (card
           HAND_CAPACITY - 1) is selected, go to card 0 (the first and topmost card).
        */
        void moveDownHand();
        
    private:
        Card *pile = nullptr;
        Card *hand = nullptr;

        uint8_t pileCapacity;
        uint8_t pileSize = 0;

        uint8_t selectedHandPos = 0;

};

#endif
