#include <deck.h>
#include <constants.h>

#include <gint/kmalloc.h>
#include <gint/display.h>

#include <string.h>
#include <stdio.h>

Deck::Deck() {
    // Allocate the pile and hand in memory
    pile = (Card*) kmalloc(sizeof(Card)*DEFAULT_PILE_MAX, NULL);
    hand = (Card*) kmalloc(sizeof(Card)*HAND_CAPACITY, NULL);

    // Populate the hand with NONE, indicating no card stored
    for (uint8_t i = 0; i < HAND_CAPACITY; i++) {
        hand[i] = NONE;
    }

    // Set capacity to default
    pileCapacity = DEFAULT_PILE_MAX;
}

void Deck::addCard(Card card) {
    // If pile size has reached capacity
    if (pileSize == pileCapacity) {
        // Reallocate with adjusted capacity

        // Allocate space for a backup
        Card *backup = (Card*) kmalloc(sizeof(Card)*pileCapacity, NULL);
        // Copy contents of pile to backup
        memcpy(backup, pile, sizeof(Card)*pileCapacity);

        // Reallocate pile with 2x the previous capacity
        kfree(pile);
        pile = (Card*) kmalloc(sizeof(Card)*pileCapacity*2, NULL);
        // Restore backup
        memcpy(pile, backup, sizeof(Card)*pileCapacity);

        kfree(backup); // Free backup from memory
        pileCapacity *= 2; // Increase capacity variable to 2x
    }

    pile[pileSize++] = card; // Add card to bottom of pile and increment size
}

void Deck::drawHand() {
    selectedHandPos = 0; // Reset selected position to 0 (top)

    // Copy first HAND_CAPACITY cards from pile to hand
    for (uint8_t i = 0, j = 0; i < pileSize, j < HAND_CAPACITY; i++) {
        if (pile[i] != NONE) {
            hand[j++] = pile[i];
        }
    }

    // Move remaining cards in pile HAND_CAPACITY to the left
    for (uint8_t i = 0; i < pileSize; i++) {
        if (i < pileSize - HAND_CAPACITY) {
            pile[i] = pile[i+HAND_CAPACITY];
        } else {
            pile[i] = NONE; // Remove duplicate cards at the back
        }
    }

    // Reduce pile size by HAND_CAPACITY as it just lost
    // HAND_CAPACITY cards
    pileSize -= HAND_CAPACITY;
}

/* cardToStr()

   Convert Card enum to string of the name of the card.

   E.g. Card.FIRST_AID becomes "First Aid".

   Used to display the card to the player.

   @card    Card to get name of

   Returns the name of the card in string (char*) format.
*/
char *cardToStr(Card card) {
    switch (card) {
        case MOVE: {
            return "Move";
        }
        case SHOOT: {
            return "Shoot";
        }
        case PUNCH: {
            return "Punch";
        }
        case KNOCKBACK: {
            return "Knockback";
        }
        case FIRST_AID: {
            return "First Aid";
        }
        case GRENADE: {
            return "Grenade";
        }
        case POISON_GAS: {
            return "Poison Gas";
        }
        case SUICIDE_BOMB: {
            return "Suicide Bomb";
        }
        case FLAMETHROWER: {
            return "Flamethrower";
        }
        case SHIELD: {
            return "Shield";
        }
        default: {
            return "Unknown";
        }
    }
}

void Deck::showHand() {
    uint8_t y = (DHEIGHT - 64) / 2;

    // Iterate through each card in hand
    for (uint8_t i = 0; i < HAND_CAPACITY; i++) {
        // If card is selected, put a > before
        char str[30];
        sprintf(str, "%c %s", ((i == selectedHandPos) ? '>' : ' '), cardToStr(hand[i]));
        dtext(10, y, C_BLACK, str); // Display card
        y += 16; // Move down the list
    }
}

void Deck::discardHand() {
    // Move each card in hand to the bottom of the pile
    for (uint8_t i = 0; i < HAND_CAPACITY; i++) {
        if (hand[i] != NONE) { // If there is a card at that index
            addCard(hand[i]); // Add to bottom of pile
            hand[i] = NONE; // Empty hand
        }
    }
}

void Deck::moveUpHand() {
    // If selection is at top of list (card 0)
    if (selectedHandPos == 0) {
        // Wrap around to the bottom of the list (card HAND_CAPACITY - 1)
        selectedHandPos = HAND_CAPACITY - 1;
    } else {
        selectedHandPos--; // Decrement selection position
    }
}

void Deck::moveDownHand() {
    // Increment position and if it exceeds or equals HAND_CAPACITY
    // wrap around back to top (card 0)
    if (++selectedHandPos >= HAND_CAPACITY) {
        selectedHandPos = 0;
    }
}
