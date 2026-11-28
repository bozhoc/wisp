# wisp

\> Write light.

A lightweight text editor written in C++ with Qt 6

## Features

- Open, edit and save files
- Open folders and browse their files in the side panel
- Auto-indent, bracket and quote auto-closing
- Zoom in and out (Ctrl +/-)
- Dark theme
- Generic syntax highlighting (keywords, types, strings, numbers, comments). Not language-aware yet.

## Theming

Wisp ships with a built-in dark theme. To use your own, create a file named `style.css` in the config folder below and restart Wisp. Changes apply on the next start.

| Platform | Config folder                        |
| -------- | ------------------------------------ |
| Linux    | `~/.config/wisp`                     |
| macOS    | `~/Library/Preferences/wisp`         |
| Windows  | `C:\Users\<user>\AppData\Local\wisp` |

## Requirements

- Qt 6 (Widgets module)
- CMake 3.16 or newer
- C++17 compiler (GCC, Clang or MSVC)

On Debian and Ubuntu, the dependencies can be installed with:

```
sudo apt install qt6-base-dev cmake build-essential
```

## Build

```
git clone https://github.com/bozhoc/wisp.git
cd wisp
cmake -S . -B build
cmake --build build
```

Run it with:

```
./build/Wisp
```

## Platform support

| Platform | Status         |
| -------- | -------------- |
| Linux    | Tested         |
| Windows  | Not yet tested |
| macOS    | Not yet tested |

## License

See [LICENSE](LICENSE)
