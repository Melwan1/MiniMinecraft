#pragma once

namespace minimc {

    struct Mouse {
        float last_x, last_y;
        bool first_mouse = true;
        bool focused = true;
    };

} // namespace minimc
