cmake_minimum_required(VERSION 3.10)

#--------------------------
# Mesh project
#--------------------------
project(aisotest)
cmake_policy(SET CMP0167 NEW)

set(CMAKE_CXX_STANDARD 11)
set(ROOT_DIR ${PROJECT_SOURCE_DIR})

# ÉèÖÃboostÄ¿Â¼"
list(APPEND CMAKE_PREFIX_PATH "C:/Boost")
find_package(Boost 1.19.0 REQUIRED)

message("Boost_INCLUDE_DIRS " "${Boost_INCLUDE_DIRS}")
message("Boost_LIBRARIES " "${Boost_LIBRARIES}")

include_directories(
#   ${ROOT_DIR}/3rd
  "${ROOT_DIR}/include"
  ${Boost_INCLUDE_DIRS}
)

set(HEADER_FILES
    ${ROOT_DIR}/include/kd_tree.hpp
    ${ROOT_DIR}/include/asio_tcp_echo.hpp
)

set(BIN_OUTPUT_DIR ${ROOT_DIR}/bin/bin)
set(DEP_LIB_DIR ${BIN_OUTPUT_DIR})

#--------------------------
# Building mesh source.
#--------------------------
message(STATUS "Start to build all source...")
add_executable(main src/main.cpp ${HEADER_FILES})
 target_link_libraries(main ${Boost_LIBRARIES})