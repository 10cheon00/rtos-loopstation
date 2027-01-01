add_library(loopstation_app STATIC)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/input/configs
)

add_subdirectory(drivers)
add_subdirectory(libraries)
add_subdirectory(messages)
add_subdirectory(stores)
add_subdirectory(tasks)
add_subdirectory(types)
add_subdirectory(utils)

target_link_libraries(loopstation_app PUBLIC
    stm32cubemx
)
