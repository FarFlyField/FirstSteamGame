// main.cpp — where the program starts. Kept tiny on purpose:
// it just creates the Game and runs it.
#include "Game.h"

int main()
{
    Game game;   // constructor opens the window (see Window.h)
    game.run();  // loop until the window is closed
    return 0;    // game's destructor runs here and closes the window: RAII at work
}
