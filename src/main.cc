#include "game.hh"

int main(const int argc, char **argv) {
    (void) argc;
    (void) argv;

    const auto game = Game::make_unique();

    game->main(argc, argv);
}
