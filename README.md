# BMP Watermark Project

![CI](https://github.com/Chduck/BMP-Watermark-Project/actions/workflows/ci.yml/badge.svg)

A C++17 command-line application that adds a semi-transparent BMP watermark to another BMP image.

## Features

- Blends the watermark with the original image using equal weights.
- Places the watermark in the bottom-right corner.
- Reports file, format, and watermark-size errors without an unhandled crash.

## Supported format and limitations

The application supports 24-bit, uncompressed BMP files. The watermark must fit inside the original image.s
The current blending coefficient is `alpha = 0.5`:

$C_{result} = C_{original}*(1-alpha) + C_{watermark}*alpha$

## Project structure

```
.
├── .github/
│   └── workflows/
│       └── ci.yml
├── include/
│   ├── bmp.hpp
│   └── watermark.hpp
├── src/
│   ├── bmp.cpp
│   ├── main.cpp
│   └── watermark.cpp
├── tests/
│   ├── original.bmp
│   ├── original2.bmp
│   ├── expected.bmp
│   ├── watermark.bmp
│   ├── watermark2.bmp
│   └── test.cpp
├── CMakeLists.txt
└── README.md
```

## Requirements

- C++17-compatible compiler.
- CMake 3.16 or newer.

## Build

Run these commands from the repository root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Usage

```bash
./build/watermark <original.bmp> <watermark.bmp> <output.bmp>
```

Example using the images included in this repository:

```bash
./build/watermark tests/original.bmp tests/watermark.bmp result.bmp
```

![Initial image](tests/original.bmp) ![Watermark](tests/watermark.bmp)

![Resulting image](tests/expected.bmp)

If the number of arguments is incorrect, the program prints a usage message. File and format errors are reported as `Error: ...` and the program exits with a non-zero status.

## Tests

The test suite uses the 5 BMP files in `tests/`:

- `original.bmp`
- `original2.bmp`
- `expected.bmp`
- `watermark.bmp`
- `watermark2.bmp`

It checks:

- known values for pixel blending;
- loading `original.bmp`, `watermark.bmp` and `expected.bmp`;
- saving and loading images again, then comparing every pixel;
- watermark placement;
- rejection of a watermark that does not fit;
- applying a watermark does not modify the watermark image itself;
- rejection of wrong type files.

Run tests after building:

```bash
ctest --test-dir build --output-on-failure
```

## Continuous integration

GitHub Actions runs on every push to `main` and every pull request targeting `main`. The workflow configures CMake, builds the executable and test target, and runs CTest on `ubuntu-latest`.

## Team

| Participant | Responsibility |
|---|---|
| Sevastyan Stepanov | BMP image loading and saving, watermark blending and placement |
| Andrew Yudin | Integration, command-line interface, tests, CMake, CI and documentation |

## Possible improvements

- Allow selecting the watermark position through command-line options.
- Make the blending coefficient configurable.
- Allow applying multiple watermarks at once
