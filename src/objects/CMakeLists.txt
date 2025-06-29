target_sources(libmc PRIVATE
        lookup_texture_map.hh

        cube.cc cube.hh
        cube_info.cc cube_info.hh

        screen.cc screen.hh

        block_type_enum.hh
        face_type_enum.hh
        item_type_enum.hh
        texture_type_enum.hh

        chunk.cc chunk.hh
        world_generator.cc world_generator.hh
)