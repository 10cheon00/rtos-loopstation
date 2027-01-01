target_sources(loopstation_app PRIVATE
    dsp_dispatcher.cpp
    dsp_utils.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_subdirectory(fx)
