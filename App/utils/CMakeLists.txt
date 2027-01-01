target_sources(loopstation_app PRIVATE
    utils.cpp
    mutex_guard.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
