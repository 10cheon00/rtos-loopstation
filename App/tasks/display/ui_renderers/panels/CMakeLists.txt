target_sources(loopstation_app PRIVATE
    panel_renderer.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
