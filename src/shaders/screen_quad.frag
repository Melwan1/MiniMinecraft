#version 410 core

uniform sampler2D screen_texture;
uniform sampler2D hotbar_texture;
uniform sampler2D hotbar_selection_texture;
uniform sampler2D crosshair_texture;
uniform sampler2DArray item_block_texture;

uniform int window_width;
uniform int window_height;

in vec2 uv;
flat in int texture_enum;
flat in int texture_index;

layout (location = 0) out vec4 output_color;

int CHAR_WIDTH = 5;
int CHAR_HEIGHT = 7;
int PADDED_CHAR_WIDTH = CHAR_WIDTH + 1;
int PADDED_CHAR_HEIGHT = CHAR_HEIGHT + 1;


// represent each pixel line by an bitmap integer
// because each row has 5 pixels, each element goes from 0 to 31 and the bit of index i represents if the pixel at index i is lit.
const int font_data[37 * 7] = int[](
// integers from 0 to 9
14, 17, 17, 17, 17, 17, 14,
4, 12, 4, 4, 4, 4, 14,
14, 17, 1, 2, 4, 8, 31,
14, 17, 1, 6, 1, 17, 14,
2, 6, 10, 18, 31, 2, 2,
31, 16, 30, 1, 1, 17, 14,
6, 8, 16, 30, 17, 17, 14,
31, 1, 2, 4, 8, 8, 8,
14, 17, 17, 14, 17, 17, 14,
0, 0, 0, 0, 0, 0, 0, // 9 - fixme
// letters from A to Z
14, 17, 17, 15, 1, 2, 12, // A = 10
14, 17, 17, 31, 17, 17, 17, // B = 11
30, 17, 17, 30, 17, 17, 30, // C = 12
14, 17, 16, 16, 16, 17, 14, // D = 13
28, 18, 17, 17, 17, 18, 28, // E = 14
31, 16, 16, 30, 16, 16, 31, // F = 15
31, 16, 16, 30, 16, 16, 16, // G = 16
17, 17, 17, 31, 17, 17, 17, // H = 17
14, 4, 4, 4, 4, 4, 14, // I = 18
16, 16, 16, 16, 16, 16, 31, // J = 19
17, 27, 21, 17, 17, 17, 17, // K = 20
17, 25, 21, 19, 17, 17, 17, // L = 21
14, 17, 17, 17, 17, 17, 14, // M = 22
30, 17, 17, 30, 16, 16, 16, // N = 23
30, 17, 17, 30, 20, 18, 17, // O = 24
14, 17, 16, 14, 1, 17, 14, // P = 25
31, 4, 4, 4, 4, 4, 4, // Q = 26
17, 17, 17, 17, 17, 17, 14, // R = 27
17, 17, 10, 4, 10, 17, 17, // S = 28
17, 17, 10, 4, 4, 4, 4, // T = 29
31, 1, 2, 4, 8, 16, 31, // U = 30
// other characters : ' ', ':', '.', '-', '+', '/'
0, 0, 0, 0, 0, 0, 0, // whitespace = 31
0, 12, 12, 0, 12, 12, 0, // colon = 32
0, 0, 0, 0, 0, 12, 12, // dot = 33
0, 0, 0, 14, 0, 0, 0, // minus = 34
0, 4, 4, 31, 4, 4, 0, // plus = 35
1, 2, 2, 4, 8, 8, 16 // divide = 36
);

bool isPixelLit(int char_index, int pixel_x, int pixel_y) {
    if (char_index < 0 || char_index >= 37 || pixel_x < 0 || pixel_x >= CHAR_WIDTH || pixel_y < 0 || pixel_y >= CHAR_HEIGHT) {
        return false;
    }
    int row_data = font_data[char_index * CHAR_HEIGHT + CHAR_HEIGHT - pixel_y - 1];
    return ((row_data >> (CHAR_WIDTH - 1 - pixel_x)) & 1) == 1;
}

vec4 renderText(vec2 screen_pos, int text_start_x, int text_start_y, int text_scale) {
    int text[10] = int[](25, 24, 28, 18, 29, 18, 24, 23, 32, 31); // POSITION: 
    int text_size = 10;

    int pixel_x = int(screen_pos.x);
    int pixel_y = int(screen_pos.y);

    // calculate relative position to the start of the text
    int relative_pos_x = pixel_x - text_start_x;
    int relative_pos_y = pixel_y - text_start_y;

    if (relative_pos_x < 0 || relative_pos_y < 0 || relative_pos_x >= text_size * PADDED_CHAR_WIDTH * text_scale || relative_pos_y >= CHAR_HEIGHT * text_scale) {
        return vec4(0.0, 0.0, 0.0, 0.0);
    }

    // calculate the character index the pixel is in
    int char_index = relative_pos_x / (PADDED_CHAR_WIDTH * text_scale);
    if (char_index >= text_size) {
        return vec4(0.0, 0.0, 0.0, 0.0);
    }

    int char_x = (relative_pos_x % (PADDED_CHAR_WIDTH * text_scale)) / text_scale;
    int char_y = relative_pos_y / text_scale;

    if (char_x >= CHAR_WIDTH) {
        return vec4(0.0, 0.0, 0.0, 0.0);
    }

    if (isPixelLit(text[char_index], char_x, char_y)) {
        return vec4(1.0, 1.0, 1.0, 1.0);// white text
    }

    return vec4(0.0, 0.0, 0.0, 0.0);// transparent
}

void main() {
    vec4 cursor_color;

    int pixel_x = abs(int(uv.x * window_width) - window_width / 2);
    int pixel_y = abs(int(uv.y * window_height) - window_height / 2);

    vec4 ui_texture;
    // SCREEN
    if (texture_enum == 0)
    {
        vec2 screen_pos = vec2(uv.x * window_width, uv.y * window_height);

        vec4 text_color = renderText(screen_pos, 50, 50, 10);
        // OLD CROSSHAIR CODE
        //        if (max(pixel_x, pixel_y) <= 8 && (pixel_x <= 1 || pixel_y <= 1))
        //        {
        //            cursor_color = vec4(0.5, 0.5, 0.5, 0);
        //        } else {
        //            cursor_color = vec4(0, 0, 0, 0);
        //        }

        //        ui_texture = texture(screen_texture, uv) + text_color + cursor_color;
        ui_texture = texture(screen_texture, uv) + text_color;
    }
    // HOTBAR
    else if (texture_enum == 1)
    {
        ui_texture = texture(hotbar_texture, uv);
        if (ui_texture == vec4(0, 0, 0, 1))
        {
            ui_texture.a = 0;
        }
        else {
            ui_texture.a = 0.5;
        }
    }
    // HOTBAR_SELECTION
    else if (texture_enum == 2)
    {
        ui_texture = texture(hotbar_selection_texture, uv);
        if (distance(ui_texture, vec4(0, 0, 0, 1)) <= 0.5)
        {
            ui_texture.a = 0;
        }
    }
    // HOTBAR_FLAT_ITEM
    else if (texture_enum == 3)
    {
        ui_texture = texture(item_block_texture, vec3(uv, texture_index));
        if (ui_texture == vec4(0, 0, 0, 1))
        {
            ui_texture.a = 0;
        }
    }
    // HOTBAR_CUBE_ITEM
    else if (texture_enum == 4)
    {
        ui_texture = texture(item_block_texture, vec3(uv, texture_index));
        if (ui_texture == vec4(0, 0, 0, 1))
        {
            ui_texture.a = 0;
        }
    }
    // CROSSHAIR
    else if (texture_enum == 5)
    {
        ui_texture = texture(crosshair_texture, uv);
        if (distance(ui_texture, vec4(0, 0, 0, 1)) <= 0.5)
        {
            ui_texture.a = 0;
        } else {
            ui_texture.a = 0.7;
        }
    }



    output_color = ui_texture;
}