cmake_minimum_required(VERSION 3.10)
project(bayan)
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

set(CMAKE_CXX_STANDARD 17)

# Ищем Boost (обязательно указываем, что он установлен в MSYS2)
set(BOOST_ROOT "C:/msys64/ucrt64")
find_package(Boost CONFIG REQUIRED COMPONENTS program_options filesystem)

add_executable(bayan src/main.cpp)

# Подключаем заголовочные файлы Boost
target_include_directories(bayan PRIVATE ${Boost_INCLUDE_DIRS} include)

# Линкуем библиотеки
target_link_libraries(bayan PRIVATE Boost::program_options Boost::filesystem)