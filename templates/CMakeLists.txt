set(TEMPLATE_NAME "texture")

add_executable(template ${CMAKE_CURRENT_SOURCE_DIR}/${TEMPLATE_NAME}.cpp)

target_link_libraries(template PRIVATE marx_graphics)