cmake_minimum_required(VERSION 3.10.0)
project(TCP_Chatting_App VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Keep executables in a dedicated build output directory.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_executable(chat_server src/server.cpp)
add_executable(chat_client src/client.cpp)

target_link_libraries(chat_server PRIVATE pthread)
target_link_libraries(chat_client PRIVATE pthread)

option(BUILD_LEGACY_DEMO "Build legacy socket demo target" OFF)
if(BUILD_LEGACY_DEMO)
	add_executable(socket_demo src/main.cpp)
endif()

