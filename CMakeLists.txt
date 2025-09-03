cmake_minimum_required(VERSION 3.10)
project(Matchmaking)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add all source files
set(SOURCES
    Main.cpp
    Matching.cpp
    ObjectAccessor.cpp
)

# Add all header files (optional, for IDEs)
set(HEADERS
    Matching.h
    ObjectAccessor.h
    Player.h
    Rank.h
)

add_executable(Matchmaking ${SOURCES} ${HEADERS})
