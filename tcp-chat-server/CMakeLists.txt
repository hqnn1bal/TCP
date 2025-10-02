cmake_minimum_required(VERSION 3.10)
project(tcp-chat)

add_definitions(-D_WIN32_WINNT=0x0A00)

set(CMAKE_CXX_STANDARD 17)

find_package(Boost 1.70 REQUIRED COMPONENTS system)

add_executable(tcp-server server/main.cpp server/Server.cpp server/ChatsSession.cpp)
target_link_libraries(tcp-server Boost::system)

add_executable(tcp-client client/main.cpp)
target_link_libraries(tcp-client Boost::system)
