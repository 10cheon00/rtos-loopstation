target_sources(loopstation_app PRIVATE
    track_state_machine_context.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_subdirectory(configs)
add_subdirectory(states)
