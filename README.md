# gp5_to_midi

Convert Guitar Pro 5 (.gp5) files to MIDI using a C++ parser generated from Kaitai Struct.

## Features
- Parse Guitar Pro 5 binary format
- Export MIDI data
- Simple command-line workflow

## Requirements
- CMake
- C++ compiler with C++17 support

## Build
```sh
cmake -S . -B build
cmake --build build --config Release
```

### Visual Studio
When generating a Visual Studio solution, use the following options:
```sh
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

## Usage
```sh
./build/Release/gp5_to_midi <input.gp5> <output.mid>
```

## Notes
- The Kaitai Struct definition is based on https://github.com/TadaoYamaoka/gp5_file_format.
- Parts of the implementation were inspired by alphaTab: https://github.com/CoderLine/alphaTab.

## License
See [LICENSE](LICENSE).
