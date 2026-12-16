# nim-level-builder

A [Geode](https://geode-sdk.org/) plugin for Geometry Dash that uses **NVIDIA NIM** to generate/build levels from a text prompt.

Describe the level you want ("a fiery demon-inspired level with moving platforms"), and the plugin asks an NVIDIA NIM language model to design the level, then places the objects directly into the Geometry Dash level editor.

## How it works

1. You open the Geometry Dash level editor.
2. Open the plugin popup ("NIM: Build Level" from the main menu or a bound key).
3. Type a description of the level you want.
4. The plugin sends the prompt to NVIDIA NIM (an LLM such as `nvidia/nemotron-4-340b-instruct`).
5. NIM returns a JSON level design (object placements, colors, triggers).
6. The plugin parses the design and spawns the objects in the editor.

## Requirements

- Geometry Dash 2.2 with [Geode](https://geode-sdk.org/) installed
- A C++ toolchain (MSVC on Windows, Clang on macOS)
- The [geode-sdk](https://github.com/geode-sdk/geode-sdk) checkout
- An NVIDIA API key (`nvapi-...`) from [build.nvidia.com](https://build.nvidia.com), **or** a self-hosted NIM container

## Building

```bash
# 1. Clone/extract this folder next to your geode-sdk checkout, or set GEODE_DIR.
cd geode-nim-level-builder

# 2. Configure (adjust GEODE_DIR to your geode-sdk location)
cmake -S . -B build -DGEODE_DIR=C:/path/to/geode-sdk

# 3. Build
cmake --build build --config Release

# 4. The DLL is copied to the project root as nim-level-builder.dll
#    Copy it into your Geode mods folder:
#    %APPDATA%/Geode/mods/  (Windows)
#    ~/.config/geode/mods/  (macOS/Linux)
```

### CMake options

| Option | Description |
|--------|-------------|
| `GEODE_DIR` | Path to the geode-sdk checkout (required) |

## Configuration

The first time you open the generator, the plugin reads these values from Geode's mod save data:

| Key | Default | Description |
|-----|---------|-------------|
| `nim-api-key` | *(empty)* | Your NVIDIA API key (`nvapi-...`) |
| `nim-base-url` | `https://integrate.api.nvidia.com` | NIM endpoint (cloud or self-hosted container) |
| `nim-model` | `nvidia/nemotron-4-340b-instruct` | LLM model id for level design |

There is no in-game settings menu yet. Set them once via Geode's mod configuration or by editing the mod's save file (`<geode>/settings/saves/nim-level-builder.gmd` or equivalent), then restart Geometry Dash.

### Self-hosted NIM

If you run a NIM container locally (e.g. `http://localhost:8000`), set:

- `nim-base-url` → `http://localhost:8000`
- `nim-api-key` → (leave empty — self-hosted NIM needs no key)
- `nim-model` → the model name your container serves

The plugin will route to the container's `/v1/infer` endpoint automatically.

## In-game usage

1. Launch Geometry Dash with Geode.
2. Enter the level editor.
3. Press the plugin button (added to the main menu) or open the popup.
4. Type your level idea and hit **Generate with NIM**.
5. The generated objects appear in the editor. Save the level as usual.

## Files

```
project.yml          # Geode mod metadata
CMakeLists.txt       # Build configuration (requires GEODE_DIR)
src/main.cpp         # Plugin entry point + main menu button
src/NIMClient.cpp    # NVIDIA NIM REST client (WinHTTP on Windows)
src/LevelBuilder.cpp # JSON parser + editor object spawner
src/LevelGenerator.cpp # In-game popup UI
include/*.h          # Headers
```

## Notes & limitations

- **Parsing**: NIM's JSON output is parsed with a small built-in parser. If the model returns markdown fences or extra text, the plugin strips common fences automatically.
- **Object IDs**: The model is instructed to use common GD object ids, but it may invent ids. Unknown ids will simply not spawn.
- **Thread safety**: Generation runs on a background thread; UI updates are marshaled back to the main thread via Geode's scheduler.
- **HTTPS**: The bundled HTTP client uses WinHTTP on Windows (native TLS). Other platforms need a TLS-capable transport.
- **Content filtering**: NVIDIA may return a placeholder image/text if the prompt triggers the safety filter. Rephrase and try again.

## License

MIT
