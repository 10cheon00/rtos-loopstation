target_sources(loopstation_app PRIVATE
    adc_rank_to_knob_map.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
