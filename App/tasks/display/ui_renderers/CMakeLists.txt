target_sources(loopstation_app PRIVATE
    ui_renderer.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_subdirectory(configs)
add_subdirectory(symbols)
add_subdirectory(panels)
add_subdirectory(widgets)
