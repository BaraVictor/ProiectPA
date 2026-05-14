cmake_minimum_required(VERSION 3.20)
project(ProiectPA C)

set(CMAKE_C_STANDARD 11)

# --- SOLUTIA PENTRU EROAREA TA ---
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

# 1. Descarca Raylib automat
include(FetchContent)
FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/5.0.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP true
)
FetchContent_MakeAvailable(raylib)

# 2. Spunem compilatorului unde sunt fisierele MySQL (cu slash-uri normale /)
include_directories("C:/Program Files/MySQL/MySQL Server 8.0/include")
link_directories("C:/Program Files/MySQL/MySQL Server 8.0/lib")

# 3. Definim fisierele noastre
add_executable(ProiectPA main.c db_manager.c db_manager.h)

# 4. Legam Raylib si biblioteca MySQL de executabilul nostru
target_link_libraries(ProiectPA PRIVATE raylib libmysql)