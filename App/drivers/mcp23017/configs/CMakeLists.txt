target_sources(loopstation_app PRIVATE
    mcp23017_gpio_map.cpp
    mcp23017_gpio_to_button_map.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
