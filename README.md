# marx-graphics

A lightweight Linux graphics library with one goal: **make working with windows easy.**

`marx-graphics` is a C++20 graphics library designed to provide a simple interface for window management and 2D rendering.

<img src="resources/showcase.gif" alt="marx-graphics showcase" width="600">

> **Development status:** The library is complete. Future updates will consist of bug fixed and minor updates.
> **Current version:** v1.0.0

## Features

- 2D renderer.
- A simple API inspired by the ease of use of SFML.
- Window creation and event polling.
- Complete rendering, including core components like rectangles, circles, lines, points, text, and images.
- Mouse, keyboard, and text-input events, including click positions, scrolling, modifier keys, and key repeat.
- UTF-8 text rendering and typing, with word wrap, alignment, spacing, and caret positions.
- Clipping, cursor shapes, fullscreen, and window size limits.
- Window config flags set before creation, such as maximized, fullscreen, undecorated, transparent, centered, and MSAA.
- Audio support via Miniaudio

## Requirements

- A C++20-compatible compiler (GCC or Clang).
- CMake.
- FreeType (Bundled in).
- GLAD (Bundled in).
- Miniaudio (Bundled in).

Additional system dependencies may be required, depending on your build configuration.

## Installation

Clone the repository:

```bash
git clone https://github.com/1mmutabl/marx-graphics.git
cd marx-graphics
```

### Option 1: Use the prebuilt library

The `lib/` directory contains the dynamically linked library.
> **Note:** the `lib/` directory appears after building the project once.

To use it in your project, include the public headers and link against the library. For example:

```bash
g++ main.cpp -Iinclude -Llib -lmarx-graphics -o example
```

Depending on how the library was built, you may need additional linker flags, libraries, or runtime library paths.

### Option 2: Build from source

You can integrate the library's source code into your project.

Add the `include/` directory to your project's include paths and compile the required implementation files from `src/`.

Check the project's build configuration and dependencies for the complete list of files and compiler flags required.

## Quick Start

The following example creates a window and handles its close event:

```cpp
#include "marx/graphics.hpp"

namespace mx = marx::graphics;
namespace events = mx::events;

int main() {
    mx::window Window;

    while (Window.is_open()) {
        while (const auto Event = Window.poll()) {
            if (Event->is<events::Close>()) {
                Window.close();
            }
        }
    }

    return 0;
}
```

This example demonstrates the basic window lifecycle:

1. Create a window.
2. Poll for events.
3. Handle the close event.
4. Close the window.

### Compile the example

```bash
g++ main.cpp -Iinclude -Llib -lmarx-graphics -o example
```

Note that additional linker flags or runtime library paths may be required, depending on your build configuration.

## Usage

See the project's examples for demonstrations of window creation, event handling, time handling, audio, and rendering.

## API Reference

The public API is exposed through the following header:

```cpp
#include "marx/graphics.hpp"
```

Browse the [`include/`](include/) directory to explore the public headers and available functionality.

API documentation is found in the [wiki](https://github.com/1mmutabl/marx-graphics/wiki), but is currently a work in progress.
Other form of documentation are [`templates/`](templates/)

## Project Structure

```text
marx-graphics/
├── lib/           # Dynamically linked library
├── dependencies/  # External dependencies
├── include/       # Public headers
├── src/           # Implementation files
├── templates/     # Templates
├── resources/     # Resources used by templates
├── Makefile       # Build configuration
├── .clang-format  # Code formatting rules
├── build.fish     # Build script
├── LICENSE        # MIT license
└── README.md
```

## Compatibility

- **C++ standard:** C++20
- **Compilers:** GCC and Clang
- **Operating system:** Linux
- **Dependencies:** GLAD, FreeType, Miniaudio

## Contributing

Bug reports and suggestions are welcome through GitHub Issues.

Contributions are not currently accepted.

# AI
AI has been used in some parts of this project, it was used to debug after hour long sessions, completing time-wasting tasks, like repetitive typing, especially found in the keyboard input header and to polish this Markdown.
Keep in mind the entire project is still human made with human ideas.

## Third-party software

- [FreeType](https://freetype.org) is bundled in `src/freetype/` and used for text rendering. Portions of this software are copyright © 2026 The FreeType Project (https://freetype.org). All rights reserved. It is used under the FreeType License (`FTL.TXT`).
- [GLAD](https://github.com/Dav1dde/glad) is used to load OpenGL.
- [Miniaudio](https://miniaud.io/) is used for audio.

## License

This project is licensed under the MIT License. See [`LICENSE`](LICENSE) for details.
