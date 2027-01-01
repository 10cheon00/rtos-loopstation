target_sources(loopstation_app PRIVATE
    input_task.cpp
    input_event_sender.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
