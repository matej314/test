cmake_minimum_required (VERSION 3.8)

project (piskvorkyfinal)

add_executable (piskvorkyfinal
    "main.cpp"
    "spolocne.h"
    "vstup.cpp" "vstup.h"
    "plocha.cpp" "plocha.h"
    "skore.cpp" "skore.h"
    "singleplayer.cpp" "singleplayer.h"
    "multiplayer.cpp" "multiplayer.h"
    "algoritmus.cpp" "algoritmus.h"
)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET piskvorkyfinal PROPERTY CXX_STANDARD 20)
endif()
