target_sources(loopstation_app PRIVATE
    gmg12864_lcd.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
