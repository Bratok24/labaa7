cmake_minimum_required(VERSION 3.15)
project(bayan)

if(POLICY CMP0091)
  cmake_policy(SET CMP0091 NEW)
endif()

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")
endif()

set(CMAKE_CXX_STANDARD 17)

# Поиск Boost
if(WIN32 AND EXISTS "C:/msys64/ucrt64")
    set(BOOST_ROOT "C:/msys64/ucrt64")
endif()

find_package(Boost CONFIG REQUIRED COMPONENTS program_options filesystem)
add_executable(bayan src/main.cpp)

target_include_directories(bayan PRIVATE ${Boost_INCLUDE_DIRS} include)
target_link_libraries(bayan PRIVATE Boost::program_options Boost::filesystem)