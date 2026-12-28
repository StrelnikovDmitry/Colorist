# Colorist

**A lightweight, single-header C++ library for working with colors.**

Colorist provides a simple API for creating, converting, inspecting and manipulating colors using RGB, RGBA, HEX and HSL color models.

## Features

- **RGB / RGBA** — create colors and access individual components.
- **HEX Support** — parse and export 8-digit hexadecimal colors (`RRGGBBAA`).
- **HSL Support** — convert HSL to RGB and retrieve Hue, Saturation and Lightness.
- **Color Manipulation** — adjust hue, saturation and lightness.

## Getting Started

Colorist is a single-header library. Simply include `colorist.hpp` in your project:

```cpp
#include "colorist.hpp"
```

Requires **C++17** or later.

## Usage

```cpp
// Create an RGBA color
Color color(1.0, 0.2, 0.3, 1.0);

// Create a color from HEX
Color hex = Color::fromHex("FF3366FF");

// Get RGB components
double red = color.R();
double green = color.G();
double blue = color.B();

// Convert to HEX
std::string hexCode = color.toHex();

// Adjust color
color.lightenBy(0.2);
color.saturateBy(0.1);

// Get HSL components
int hue = color.H();
double saturation = color.S();
double lightness = color.L();

// Get an opaque version
Color opaque = color.getOpaque();
```

## License

Distributed under the [MIT License](LICENSE).
