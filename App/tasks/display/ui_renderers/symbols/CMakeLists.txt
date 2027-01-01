target_sources(loopstation_app PRIVATE
    measure_symbols.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
