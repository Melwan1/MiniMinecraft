#include "hotbar.hh"

namespace minimc {

    Hotbar::Hotbar(Texture *texture) : texture(texture) {}

    std::unique_ptr<Hotbar> Hotbar::make_unique(Texture *texture) { return std::make_unique<Hotbar>(texture); }

} // namespace minimc
