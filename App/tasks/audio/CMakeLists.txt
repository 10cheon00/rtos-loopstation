target_sources(loopstation_app PRIVATE
    audio_task.cpp
    audio_event_sender.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_subdirectory(dsp)
add_subdirectory(fx)
add_subdirectory(track)
