target_sources(loopstation_app PRIVATE
    state_task.cpp
    state_task_context.cpp
    parameter_updater.cpp
    event_snapshot_updater.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_subdirectory(configs)
add_subdirectory(track_state_machine)
add_subdirectory(ui_state_machine)
