add_library(loopstation_app STATIC)

target_sources(loopstation_app PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/mui.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/mui_u8g2.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_arc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_bitmap.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_box.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_buffer.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_button.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_circle.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_cleardisplay.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_d_memory.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_d_setup.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_font.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_fonts.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_hvline.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_input_value.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_intersection.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_kerning.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_line.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_ll_hvline.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_message.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_polygon.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_selection_list.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8g2_setup.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8log.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8log_u8g2.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8log_u8x8.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_8x8.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_byte.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_cad.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_capture.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_d_st7565.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_debounce.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_display.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_fonts.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_gpio.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_input_value.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_message.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_selection_list.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_setup.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_string.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_u16toa.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc/u8x8_u8toa.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/fonts/u8g2_font_ref4x5_prop_v4_tr.c

    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/input/input_task.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/input/input_event_sender.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/adc_input/adc_input_task.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/adc_input/configs/adc_rank_to_knob_map.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/display/display_task.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/display/ui_renderers/ui_renderer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/display/ui_renderers/configs/ui_state_label_map.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/display/ui_renderers/symbols/measure_symbols.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/display/ui_renderers/widgets/knob_widget.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/display/ui_renderers/widgets/toggle_switch_widget.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/state_task.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/state_task_context.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/parameter_updater.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/event_snapshot_updater.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/configs/knob_to_parameter_map.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/configs/button_to_track_action_map.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/track_state_machine/track_state_machine_context.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/track_state_machine/configs/track_state_map.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/track_state_machine/states/track_state.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/ui_state_machine/configs/ui_transition_map.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/ui_state_machine/page/page.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/ui_state_machine/configs/ui_state_map.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/ui_state_machine/configs/panel_label_map.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/ui_state_machine/configs/fx_page_group_map.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/ui_state_machine/configs/ui_state_navigation_tree.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/system/system_task.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/audio/audio_task.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/audio/audio_event_sender.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/audio/dsp/dsp_dispatcher.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/audio/dsp/dsp_utils.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/audio/dsp/fx/dsp_fx_lpf.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/stores/system_parameter_store.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/stores/fx_parameter_store.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/stores/track_parameter_store.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/drivers/gmg12864/gmg12864_lcd.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers/mcp23017/mcp23017.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers/mcp23017/configs/mcp23017_gpio_map.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers/mcp23017/configs/mcp23017_gpio_to_button_map.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers/xl5050_rgbw/xl5050_rgbw.cpp


    ${CMAKE_CURRENT_SOURCE_DIR}/utils/utils.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utils/mutex_guard.cpp
)

target_include_directories(loopstation_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/csrc
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/u8g2/cppsrc

    ${CMAKE_CURRENT_SOURCE_DIR}/types
    ${CMAKE_CURRENT_SOURCE_DIR}/types/parameter
    ${CMAKE_CURRENT_SOURCE_DIR}/types/parameter/values
    ${CMAKE_CURRENT_SOURCE_DIR}/messages
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/input
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/input/configs
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/adc_input
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/adc_input/configs
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/display
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/display/ui_renderers
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/display/ui_renderers/configs
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/display/ui_renderers/symbols
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/display/ui_renderers/widgets
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/configs
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/ui_state_machine
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/ui_state_machine/configs
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/ui_state_machine/page
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/ui_state_machine/states
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/track_state_machine
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/track_state_machine/configs
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/state/track_state_machine/states
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/system
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/audio
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/audio/fx
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/audio/track
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/audio/dsp
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks/audio/dsp/fx
    ${CMAKE_CURRENT_SOURCE_DIR}/stores
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers/gmg12864
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers/mcp23017
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers/mcp23017/configs
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers/xl5050_rgbw
    ${CMAKE_CURRENT_SOURCE_DIR}/utils
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(loopstation_app PUBLIC
    stm32cubemx
)
