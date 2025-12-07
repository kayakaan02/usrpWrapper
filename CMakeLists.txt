cmake_minimum_required(VERSION 3.10)
project(usrpWrapper)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
find_package(UHD REQUIRED)
find_package(BOOST REQUIRED)

add_executable(usrpWrapper
    src/usrpdriver.cpp
)

target_include_directories(usrpWrapper PUBLIC ${BOOST_INCLUDE_DIRS})
target_include_directories(usrpWrapper PUBLIC ${UHD_INCLUDE_DIRS})
target_link_libraries(usrpWrapper ${UHD_LIBRARIES})
target_include_directories(usrpWrapper
    PUBLIC ${CMAKE_SOURCE_DIR}/include
)
target_link_libraries(usrpWrapper uhd)
