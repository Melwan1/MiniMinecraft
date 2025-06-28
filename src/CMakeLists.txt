target_sources(libmc PRIVATE
        game.cc game.hh
        program.cc program.hh
        shader.cc shader.hh
        camera.cc camera.hh
        mouse.cc mouse.hh
        vertex.cc vertex.hh
        screen_vertex.cc screen_vertex.hh
        hotbar.cc hotbar.hh
        error_handling.hh)

target_sources(main PRIVATE main.cc)

add_subdirectory(math)
add_subdirectory(objects)
add_subdirectory(textures)
