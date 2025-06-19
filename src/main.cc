#include "game.hh"

int main(const int argc, char **argv) {
    (void) argc;
    (void) argv;

    const auto game = minimc::Game::make_unique();

    game->loop();
}
