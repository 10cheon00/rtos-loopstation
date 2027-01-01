target_sources(loopstation_app PRIVATE
    track_state_map.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
