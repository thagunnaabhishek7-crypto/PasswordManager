=========================================================
 Password Manager
=========================================================

1. REQUIRED LIBRARIES
=========================================================

The app uses a few third-party libraries. Most of them are
pretty big, so you'll need to install them yourself (links
down below if you want to grab them directly).

  1. SFML (v3.0 or newer)
     Used for all the graphics and window stuff.
     - Website: https://www.sfml-dev.org/
     - It's the big one. On Windows you'll want the prebuilt
       MSVC package: https://www.sfml-dev.org/download/sfml/3.0/

  2. OpenSSL (1.1 or 3.x)
     Handles the AES encryption and SHA-256 hashing.
     - Website: https://www.openssl.org/
     - Windows builds: https://slproweb.com/products/Win32OpenSSL.html

  3. nlohmann/json
     Just for reading/writing JSON (config, blockchain data).
     - https://github.com/nlohmann/json
     - Header-only, already included at include/nlohmann/json.hpp.

To save yourself the hassle, install SFML and OpenSSL through
your package manager instead of manually:

  macOS  -> brew install sfml openssl
  Ubuntu -> sudo apt install libsfml-dev libssl-dev
  Fedora -> sudo dnf install SFML-devel openssl-devel

=========================================================
2. COMPILING INSTRUCTIONS
=========================================================

Needed CMake 3.21+ and a C++17 compiler. The whole
project is built with CMake, so it's just a few commands.

macOS:
  brew install cmake sfml openssl
  cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
  cmake --build build -j
  ./build/bin/PasswordManager


Linux (Debian/Ubuntu):
  sudo apt install cmake g++ libsfml-dev libssl-dev
  cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
  cmake --build build -j
  ./build/bin/PasswordManager


Windows:
  1. Install Visual Studio 2022 (C++ desktop workload) + CMake.
  2. Extract the SFML 3 prebuilt package somewhere and install
     OpenSSL.
  3. cmake -S . -B build -DCMAKE_PREFIX_PATH="C:\path\to\SFML-3.x;C:\path\to\OpenSSL" -DCMAKE_BUILD_TYPE=Release
  4. cmake --build build --config Release -j
  5. .\build\bin\Release\PasswordManager.exe
     (If it complains about missing libssl DLLs, copy them from
     your OpenSSL bin folder next to the .exe.)


Note:
- The first time you run it, it creates a data/ folder (holds the
  encrypted vault, config, and chain.json). So always start the app
  from the folder that has assets/ and data/ in it.
