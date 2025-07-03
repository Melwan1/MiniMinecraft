target_sources(libmc PRIVATE
        game.cc game.hh
        program.cc program.hh
        shader.cc shader.hh
        camera.cc camera.hh
        mouse.cc mouse.hh
        vertex.cc vertex.hh
        display_info.cc display_info.hh
        error_handling.hh)

target_sources(main PRIVATE main.cc)

add_subdirectory(math)
add_subdirectory(objects)
add_subdirectory(world)
add_subdirectory(textures)
add_subdirectory(hud)