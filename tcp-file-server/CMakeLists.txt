cmake_minimum_required(VERSION 3.10)

project(tcp-file-server)

set(CMAKE_CXX_STANDARD 17)

find_package(Boost 1.70 REQUIRED COMPONENTS system)

add_executable(server Server/main.cpp Server/Server.cpp Server/Session.cpp Server/Utils.cpp)
target_link_libraries(server Boost::system)

add_executable(client Client/main.cpp Client/FileClient.cpp)
target_link_libraries(client Boost::system)
