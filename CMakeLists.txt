cmake_minimum_required(VERSION 3.25)
project(lesson_scratchpad LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ENABLE_ASAN "Build with AddressSanitizer" OFF)
if(ENABLE_ASAN)
  add_compile_options(-fsanitize=address,undefined -g)
  add_link_options(-fsanitize=address,undefined)
endif()

find_package(Threads REQUIRED)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(scratch src/main.cpp)
add_executable(redirect src/redirect_w_pipe.cpp)
target_compile_options(scratch PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(scratch PRIVATE Threads::Threads)
target_compile_options(redirect PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(redirect PRIVATE Threads::Threads)



add_executable(my_pipe src/my_pipe.cpp)
target_compile_options(my_pipe PRIVATE -Wall -Wextra -Wpedantic)
