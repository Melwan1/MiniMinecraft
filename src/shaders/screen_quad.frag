#version 410 core

uniform sampler2D screen_texture;
uniform sampler2D hotbar_texture;
uniform sampler2D hotbar_selection_texture;
uniform sampler2D crosshair_texture;
uniform sampler2DArray item_block_texture;
uniform sampler2D text_texture;

uniform int window_width;
uniform int window_height;

in vec2 uv;
flat in int texture_enum;
flat in int texture_index;

layout (location = 0) out vec4 output_color;

void main() {
    vec4 cursor_color;

    int pixel_x = abs(int(uv.x * window_width) - window_width / 2);
    int pixel_y = abs(int(uv.y * window_height) - window_height / 2);

    vec4 ui_texture;
    // SCREEN
    if (texture_enum == 0)
    {
        // vec2 screen_pos = vec2(uv.x * window_width, uv.y * window_height);
        ui_texture = texture(text_texture, uv) + texture(screen_texture, uv);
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