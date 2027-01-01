target_sources(loopstation_app PRIVATE
    display_task.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_subdirectory(ui_renderers)
