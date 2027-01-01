target_sources(loopstation_app PRIVATE
    knob_to_parameter_map.cpp
    button_to_track_action_map.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
