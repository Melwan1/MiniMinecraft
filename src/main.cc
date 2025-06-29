#include "game.hh"

int main() {

    const auto game = minimc::Game::make_unique();

    return game->loop();
}
