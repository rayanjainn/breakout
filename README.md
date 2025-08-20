# 🎮 Breakout

A simple **Breakout clone** built in **C++23** using [SFML](https://www.sfml-dev.org/).

## Requirements
- C++23 compiler (clang++, g++, MSVC)  
- [CMake 3.10+](https://cmake.org/)  
- [SFML 3](https://www.sfml-dev.org/)  

On macOS:
```bash
brew install sfml
```

To run locally:
```bash
git clone https://github.com/rayanjainn/breakout.git
cd breakout
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make install
./Breakout        # Run directly
open Breakout.app # On macOS bundle
```

