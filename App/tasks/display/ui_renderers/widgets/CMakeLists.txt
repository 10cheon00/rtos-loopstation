target_sources(loopstation_app PRIVATE
    knob_widget.cpp
    toggle_switch_widget.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
