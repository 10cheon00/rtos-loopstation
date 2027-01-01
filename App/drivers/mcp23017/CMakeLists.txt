target_sources(loopstation_app PRIVATE
    mcp23017.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_subdirectory(configs)
