#include <gint/display.h>
#include <gint/keyboard.h>

#include <board.h>
#include <constants.h>

int main(void)
{
	Board *board = Board::getInstance(); // Create board and obtain pointer

	while (true) {
		dclear(C_WHITE);
		dtext(10, 20, COLOUR_RED, "MILITARY's");
		int w, h;
		dsize("MILITARY's", NULL, &w, &h);
		dtext(10 + w, 20, C_BLACK, " turn");
		board->draw();
		dupdate();
		getkey();

		dclear(C_WHITE);
		dtext(10, 20, COLOUR_BLUE, "INSURGENCY's");
		dsize("INSURGENCY's", NULL, &w, &h);
		dtext(10 + w, 20, C_BLACK, " turn");
		board->draw();
		dupdate();
		getkey();

	}

	return 1;
}
