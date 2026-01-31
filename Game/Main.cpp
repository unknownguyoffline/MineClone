#include "Game.hpp"

int main()
{
    Game* game = new Game;
    game->Run();
    delete game;
}