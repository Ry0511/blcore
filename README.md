# blcore

A shared library for native Borderlands 1 plugins. It does the work that every such plugin would
otherwise repeat: it maps the engine's structures, finds its functions and globals, and provides
hooking and logging. It supports the original game (Steam and UDK) and the Enhanced version.

blcore is also needed to load modified script packages on the original game, since it removes the
check that would otherwise refuse them.

## Installation

> Ensure you have the [plugin loader](https://github.com/bl-sdk/pluginloader/releases) installed (comes with the PythonSDK)

1. Download the latest [blcore](https://github.com/Ry0511/blredirect/releases/latest) (x86 = original, x64 = enhanced)
2. Extract the downloaded archive into the root of your game install
