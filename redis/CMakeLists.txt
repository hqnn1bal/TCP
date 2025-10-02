cmake_minimum_required(VERSION 3.10)

set(CMAKE_CXX_STANDARD 17)

project(redis)

find_package(Boost 1.70 REQUIRED COMPONENTS system)

add_executable(redis-server server/main.cpp server/Server.cpp server/Session.cpp)
target_link_libraries(redis-server Boost::system)

add_executable(redis-client client/main.cpp)
target_link_libraries(redis-client Boost::system)