# SF Street Session '26

A single-file 3D street skateboarding game (C++17 + SDL2 + OpenGL 3.3). Every mesh, texture, shader and sound is generated in code, so there are no asset files.

## Build

Windows (MinGW-w64), with `SDL2.dll` next to the exe:

```powershell
g++ -O2 -std=c++17 skate.cpp -I"<SDL2_DIR>\include" -L"<SDL2_DIR>\lib" -o skate.exe -lmingw32 -lSDL2main -lSDL2 -lopengl32
```

Linux: `g++ -O2 -std=c++17 skate.cpp -o skate $(sdl2-config --cflags --libs) -lGL`
macOS: `clang++ -O2 -std=c++17 skate.cpp -o skate $(sdl2-config --cflags --libs) -framework OpenGL`

## Run

- `skate` — play (press H in game for controls)
- `skate --demo` — watch a scripted trick showcase with on-screen key captions
- `skate --record out.mp4` — render the showcase offline to MP4 (needs `ffmpeg` on PATH) plus `out.mp4.wav`
- `skate --autotest` — scripted smoke test that saves `shot_N.bmp` screenshots
