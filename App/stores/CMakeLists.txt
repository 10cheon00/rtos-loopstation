target_sources(loopstation_app PRIVATE
    system_parameter_store.cpp
    fx_parameter_store.cpp
    track_parameter_store.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
