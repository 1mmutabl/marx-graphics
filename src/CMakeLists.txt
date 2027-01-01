set(S ${CMAKE_CURRENT_SOURCE_DIR})
set(I ${CMAKE_SOURCE_DIR}/include/marx)

add_subdirectory(${S}/freetype)

add_library(marx_graphics SHARED
        ${S}/audio.cpp
        ${S}/clock.cpp
        ${S}/vector.cpp
        ${S}/window_config.cpp

        ${S}/window/events.cpp
        ${S}/window/input.cpp
        ${S}/window/lifecycle.cpp
        ${S}/window/properties.cpp
        ${S}/window/rendering.cpp
        ${S}/window/shaders.cpp
        ${S}/window/state.cpp
        ${S}/window/x11.cpp

        ${S}/input/keyboard.cpp
        ${S}/input/mouse.cpp

        ${S}/shapes/circle.cpp
        ${S}/shapes/line.cpp
        ${S}/shapes/rectangle.cpp

        ${S}/text/font.cpp
        ${S}/text/text.cpp
        ${S}/text/utf8.cpp

        ${S}/texture/sprite.cpp
        ${S}/texture/texture.cpp

        ${S}/glad/gl.c
)

target_compile_features(marx_graphics PUBLIC cxx_std_20)

set_target_properties(marx_graphics PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/lib"

        C_STANDARD 99
        C_STANDARD_REQUIRED ON
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
        POSITION_INDEPENDENT_CODE ON
)

target_include_directories(marx_graphics
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/dependencies>
        $<INSTALL_INTERFACE:include>

        PRIVATE
        ${S}
)

target_link_libraries(marx_graphics PRIVATE
        freetype
)

find_package(OpenGL REQUIRED)
find_package(X11 REQUIRED)

target_link_libraries(marx_graphics PRIVATE
        OpenGL::GL
        X11::X11
        ${CMAKE_DL_LIBS}
)

if (UNIX AND NOT APPLE)
    target_link_libraries(marx_graphics PRIVATE
            pthread
            m
    )
endif ()