#include <gint/display.h>
#include <gint/keyboard.h>
#include <gint/rtc.h>

#include <board.h>
#include <constants.h>
#include <random.h>
#include <deck.h>
#include <gint/clock.h>

Board *board;
Deck *militaryDeck;
Deck *insurgencyDeck;

void initDeck(Deck *d) {
	d->addCard(MOVE);
	d->addCard(SHIELD);
	d->addCard(PUNCH);
	d->addCard(GRENADE);
	d->addCard(SHOOT);
	d->addCard(SHOOT);
	d->addCard(MOVE);
	d->addCard(PUNCH);
	d->addCard(FLAMETHROWER);
	d->addCard(FIRST_AID);
	d->addCard(MOVE);
	d->addCard(POISON_GAS);
	d->addCard(PUNCH);
}

int turn = 0;

void draw() {
	dclear(C_WHITE);

	int w, h;

	if (turn == 0) {
		dtext(10, 20, COLOUR_RED, "MILITARY's");
		dsize("MILITARY's", NULL, &w, &h);
	} else {
		dtext(10, 20, COLOUR_BLUE, "INSURGENCY's");
		dsize("INSURGENCY's", NULL, &w, &h);
	}

	dtext(10 + w, 20, C_BLACK, " turn");

	board->draw();

	if (turn == 0) {
		militaryDeck->showHand();
	} else {
		insurgencyDeck->showHand();
	}

	dupdate();
}

void handleInput() {
	while (true) {
		pollevent();
		if (keypressed(KEY_UP)) {
			if (turn == 0) {
				militaryDeck->moveUpHand();
			} else {
				insurgencyDeck->moveUpHand();
			}
			draw();
		} else if (keypressed(KEY_DOWN)) {
			if (turn == 0) {
				militaryDeck->moveDownHand();
			} else {
				insurgencyDeck->moveDownHand();
			}
			draw();
		} else if (keypressed(KEY_F6)) {
			sleep_ms(150);
			break;
		} else {
			getkey();
		}
		sleep_ms(100);
	}

}

int main(void) {
	srand(rtc_ticks());

	board = Board::getInstance(); // Create board and obtain pointer
	militaryDeck = new Deck();
	insurgencyDeck = new Deck();

	initDeck(militaryDeck);
	initDeck(insurgencyDeck);

	while (true) {
		if (turn == 0) {
			militaryDeck->drawHand();
		} else {
			insurgencyDeck->drawHand();
		}

		draw();

		handleInput();

		if (turn == 0) {
			militaryDeck->discardHand();
		} else {
			insurgencyDeck->discardHand();
		}

		turn = 1 - turn;
	}

	dclear(C_WHITE);
	dupdate();

	getkey();

	return 1;
}
