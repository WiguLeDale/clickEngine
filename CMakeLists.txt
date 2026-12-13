cmake_minimum_required(VERSION 3.5)

project(clickEngine
    VERSION 0.1
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# warnings management
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -faligned-new")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wconversion -Wno-unused-parameter -Wdouble-promotion -Wshadow -Wsign-conversion")

# header dir & cmake config
set(CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/CMakeModules)
set(PROJECT_T_INSTALL_PATH ${PROJECT_SOURCE_DIR}/install)

#project sources---------------------------------------------------------------#
file(GLOB click_src ${PROJECT_SOURCE_DIR}/src/*.cpp
                    ${PROJECT_SOURCE_DIR}/src/math/*.cpp)
file(GLOB click_headers ${PROJECT_SOURCE_DIR}/src/*.h
                        ${PROJECT_SOURCE_DIR}/src/math/*.h)

file(GLOB cick_headers_dir
     LIST_DIRECTORIES true ${PROJECT_SOURCE_DIR}/src
                           ${PROJECT_SOURCE_DIR}/src/math)


include_directories(${project_t_headers_dir})

#create executable ------------------------------------------------------------#
add_executable(${PROJECT_NAME} src/main.cpp ${click_src} ${click_headers})

# staticly link the standard library -------------------------------------------
target_link_options(${PROJECT_NAME} PRIVATE
-static-libgcc
-static-libstdc++
-static
)

# SDL --------------------------------------------------------------------------
find_package(SDL3 CONFIG REQUIRED)
add_library(SDL3 STATIC IMPORTED)
set_target_properties(SDL3 PROPERTIES
    IMPORTED_LOCATION "C:/Workspace/libs/SDL3/lib/libSDL3.a"
    INTERFACE_INCLUDE_DIRECTORIES "C:/Workspace/libs/SDL3/include"
)

target_link_libraries(clickEngine PRIVATE SDL3::SDL3)

# bsoncxx----------------------------------------------------------------------#
# libbson
add_library(mongo::bson STATIC IMPORTED)
set_target_properties(mongo::bson PROPERTIES
    IMPORTED_LOCATION "C:/Workspace/libs/bsoncxx/lib/libbson2.a"
    INTERFACE_INCLUDE_DIRECTORIES "C:/Workspace/libs/bsoncxx/include/"
    INTERFACE_LINK_LIBRARIES "ws2_32;crypt32;secur32;shlwapi;bcrypt"
)

add_library(mongo::bsoncxx STATIC IMPORTED)
set_target_properties(mongo::bsoncxx PROPERTIES
  IMPORTED_LOCATION "C:/Workspace/libs/bsoncxx/lib/libbsoncxx-static.a"
  INTERFACE_INCLUDE_DIRECTORIES "C:/Workspace/libs/bsoncxx/include/bsoncxx/v_noabi"
  INTERFACE_COMPILE_DEFINITIONS "BSONCXX_STATIC;BSONCXX_POLY_USE_STD"
)

# bsoncxx depends on libbson
target_link_libraries(mongo::bsoncxx INTERFACE mongo::bson)
target_link_libraries(${PROJECT_NAME} PRIVATE mongo::bsoncxx)
