cmake_minimum_required(VERSION 3.15)
project(AudioDemo)
set(CMAKE_CXX_STANDARD 17)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PORTAUDIO REQUIRED portaudio-2.0)

add_executable(audio_demo main.cpp)
target_include_directories(audio_demo PRIVATE ${PORTAUDIO_INCLUDE_DIRS})
target_link_libraries(audio_demo ${PORTAUDIO_LIBRARIES})
target_link_directories(audio_demo PRIVATE ${PORTAUDIO_LIBRARY_DIRS})