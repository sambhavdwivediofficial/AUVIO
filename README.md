# AUVIO

AUVIO is a lightweight, native video and music player for Windows and Linux. It is written in C++20 with Qt 6 for the interface, FFmpeg for media decoding, and SDL2 for audio output. There is no embedded browser engine, so the application stays small and starts quickly.

## Features

- Playback of the common video and audio formats supported by FFmpeg
- Audio and video synchronization with a shared master clock
- Seek bar, play and pause, and volume control
- Hardware acceleration detection (D3D11VA and DXVA2 on Windows, VAAPI and VDPAU on Linux)
- Dark theme with a single, auto-hiding control panel
- Persistent settings stored per user
- Native window chrome on both platforms

## Download

Pre-built packages are published on the [`Releases`](https://github.com/sambhavdwivediofficial/AUVIO/releases) page.

| Platform | File |
|----------|------|
| Windows 10 and 11 (64-bit) | `AUVIO-Setup.exe` |
| Linux (x86_64, any modern distribution) | `AUVIO-<version>-x86_64.AppImage` |

On Linux, make the AppImage executable before running it:

```bash
chmod +x AUVIO-*.AppImage
./AUVIO-*.AppImage
```

## Building from source

### Requirements

- CMake 3.21 or newer
- Ninja
- A C++20 compiler: MSVC 2022 or newer on Windows, GCC 11 or newer or Clang 14 or newer on Linux
- Qt 6 (Widgets module)
- [`vcpkg`](https://github.com/microsoft/vcpkg), with the `VCPKG_ROOT` environment variable pointing to it

FFmpeg, SDL2 and Catch2 are installed automatically by vcpkg from the manifest in `vcpkg.json`.

### Windows

Run the following from a Developer PowerShell or x64 Native Tools command prompt, in the project root:

```bat
cmake --preset windows-release -DCMAKE_PREFIX_PATH="C:\Qt\6.8.0\msvc2022_64"
cmake --build --preset windows-release
```

The executable is written to `build\windows-release\bin\AUVIO.exe`. Run `windeployqt` on it to copy the Qt runtime files next to it before distributing.

### Linux

```bash
cmake --preset linux-release -DCMAKE_PREFIX_PATH="$HOME/Qt/6.8.0/gcc_64"
cmake --build --preset linux-release
```

The executable is written to `build/linux-release/bin/AUVIO`.

Adjust the Qt path in both examples to match your installation.

See [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) for the threading model and the data flow between components.

## Roadmap

- Playlist with a redesigned panel
- Hardware-accelerated decoding wired into the playback path
- GPU based video filters
- Subtitle support
- File type associations in the Windows installer

## Contributing

Issues and pull requests are welcome. Please keep changes focused, and make sure the project builds on both platforms before opening a pull request.

## License

AUVIO is released under the MIT License. See [`LICENSE`](LICENSE) for the full text.
