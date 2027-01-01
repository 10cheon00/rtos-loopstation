target_sources(loopstation_app PRIVATE
    dsp_fx_lpf.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
