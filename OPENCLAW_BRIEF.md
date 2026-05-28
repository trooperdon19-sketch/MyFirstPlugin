# MyFirstPlugin OpenClaw Brief

Use this file as durable context when working on MyFirstPlugin in OpenClaw.

## Project Summary

MyFirstPlugin is a small JUCE audio plugin project copied from the official CMake audio plugin example and wired to the local JUCE checkout.

## Important Paths

- Plugin root: `/Users/colinwilson/Documents/Lm projects/MyFirstPlugin`
- README: `/Users/colinwilson/Documents/Lm projects/MyFirstPlugin/README.md`
- CMake file: `/Users/colinwilson/Documents/Lm projects/MyFirstPlugin/CMakeLists.txt`
- Local JUCE checkout: `/Users/colinwilson/Documents/Lm projects/JUCE`
- JUCE README: `/Users/colinwilson/Documents/Lm projects/JUCE/README.md`
- Build output: `/Users/colinwilson/Documents/Lm projects/MyFirstPlugin/build/MyFirstPlugin_artefacts`

## Build Commands

```bash
cd "/Users/colinwilson/Documents/Lm projects/MyFirstPlugin"
cmake -S . -B build
cmake --build build --target MyFirstPlugin_Standalone
cmake --build build --target MyFirstPlugin_VST3
```

## OpenClaw Working Style

- Read `README.md`, `CMakeLists.txt`, and the relevant source files before changing build behavior.
- Avoid editing JUCE internals unless the problem is clearly inside JUCE.
- Keep plugin changes focused and test with the standalone target when possible.
- Treat build artifacts as generated output.

## Useful OpenClaw Prompt

```text
Use the MyFirstPlugin OpenClaw brief as context. Help me build or improve this JUCE audio plugin. Read README.md and CMakeLists.txt first, then give the exact next build or edit step.
```

