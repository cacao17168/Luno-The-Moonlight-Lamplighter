# Main
This is the source code of my game "Luno: The Moonlight Lamplighter"
## Build
### Dependencies
The project uses third-party libraries:

- [yyjson](https://github.com/ibireme/yyjson) -- JSON reading and deserialization
- [SDL2](https://github.com/libsdl-org/SDL) (along with **SDL2_Image** and **SDL2_ttf**) -- Used for cross-platform window creation, 2D rendering, input handling, image loading and TrueType font rendering

SDL2, SDL2_Image, SDL2_ttf requires manual installation via system package manager(apt, dnf, pacman, etc...).

### Build using CMake

```sh
git clone https://github.com/cacao17168/Luno-The-Moonlight-Lamplighter.git
cd Luno-The-Moonlight-Lamplighter/

cmake -S . -B build
cmake --build build
./build/luno
```

Assembling for Windows doesn't currently support.
