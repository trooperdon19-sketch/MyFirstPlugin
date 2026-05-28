# My First Plugin

JUCE/CMake audio effect plugin with a compact channel-strip style signal path:
input gain, saturation modes, filters, de-essing, compression, chorus, delay,
stereo width, output gain, limiter, metering, and preset buttons.

This project builds AU, VST3, and standalone targets.

## Requirements

- CMake 3.22+
- C++17-capable compiler
- JUCE checkout
- Platform audio plugin toolchain, such as Xcode on macOS

## Get JUCE

By default, `CMakeLists.txt` expects JUCE at `../JUCE`, matching the original
local workspace layout.

Use another JUCE checkout with:

```bash
cmake -S . -B build -DJUCE_PATH=/path/to/JUCE
```

## Build

```bash
cmake -S . -B build -DJUCE_PATH=/path/to/JUCE
cmake --build build --target MyFirstPlugin_Standalone
cmake --build build --target MyFirstPlugin_VST3
cmake --build build --target MyFirstPlugin_AU
```

## Outputs

Build artefacts appear under:

```text
build/MyFirstPlugin_artefacts/
```

## Project Structure

- `CMakeLists.txt` - JUCE plugin target and build settings
- `PluginProcessor.*` - audio parameters, DSP, state, and metering
- `PluginEditor.*` - plugin UI, controls, presets, and meter refresh
- `OPENCLAW_BRIEF.md` - local project brief/context

## License

MIT. See `LICENSE`.
