#include "game.hh"

int main(void) {

    const auto game = minimc::Game::make_unique();

    game->loop();
}
