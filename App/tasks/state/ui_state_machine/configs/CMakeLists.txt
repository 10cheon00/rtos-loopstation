target_sources(loopstation_app PRIVATE
    ui_transition_map.cpp
    ui_state_map.cpp
    panel_label_map.cpp
    fx_page_group_map.cpp
    ui_state_navigation_tree.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
