cmake_minimum_required(VERSION 3.21)

project(clickEngine
    VERSION 0.1
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# precompiled dependencies -----------------------------------------------------#
set(CLICK_LIBS_DIR "C:/Workspace/libs" CACHE PATH
    "Folder containing the precompiled SDL3 and bsoncxx libraries")
list(APPEND CMAKE_PREFIX_PATH "${CLICK_LIBS_DIR}/SDL3")
list(APPEND CMAKE_PREFIX_PATH "${CLICK_LIBS_DIR}/SDL3_image")

# project sources --------------------------------------------------------------#
# CONFIGURE_DEPENDS: a new .cpp/.h is picked up at the next build,
# without re-running the configure step by hand.
file(GLOB_RECURSE click_src CONFIGURE_DEPENDS
     ${PROJECT_SOURCE_DIR}/src/*.cpp
     ${PROJECT_SOURCE_DIR}/src/*.h)

# create executable ------------------------------------------------------------#
add_executable(${PROJECT_NAME} ${click_src})
target_include_directories(${PROJECT_NAME} PRIVATE ${PROJECT_SOURCE_DIR}/src)

# assets -----------------------------------------------------------------------#
# ON: the game reads the assets folder of the repository, no copy needed.
# OFF: it reads the "assets" folder next to the executable.
option(CLICK_USE_SOURCE_ASSETS "Read the assets straight from the repository" ON)
if(CLICK_USE_SOURCE_ASSETS)
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        CLICK_ASSETS_DIR="${PROJECT_SOURCE_DIR}/assets")
endif()

# warnings management ----------------------------------------------------------#
target_compile_options(${PROJECT_NAME} PRIVATE
    -faligned-new
    -Wall
    -Wextra
    -Wconversion
    -Wsign-conversion
    -Wshadow
    -Wdouble-promotion
)

# statically link the standard library ----------------------------------------#
target_link_options(${PROJECT_NAME} PRIVATE
    -static-libgcc
    -static-libstdc++
    -static
)

# SDL --------------------------------------------------------------------------#
find_package(SDL3 CONFIG REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3)
find_package(SDL3_image CONFIG REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE SDL3_image::SDL3_image)

# bsoncxx ----------------------------------------------------------------------#
# libbson
add_library(mongo::bson STATIC IMPORTED)
set_target_properties(mongo::bson PROPERTIES
    IMPORTED_LOCATION "${CLICK_LIBS_DIR}/bsoncxx/lib/libbson2.a"
    INTERFACE_INCLUDE_DIRECTORIES "${CLICK_LIBS_DIR}/bsoncxx/include/"
    INTERFACE_LINK_LIBRARIES "ws2_32;crypt32;secur32;shlwapi;bcrypt"
)

add_library(mongo::bsoncxx STATIC IMPORTED)
set_target_properties(mongo::bsoncxx PROPERTIES
    IMPORTED_LOCATION "${CLICK_LIBS_DIR}/bsoncxx/lib/libbsoncxx-static.a"
    INTERFACE_INCLUDE_DIRECTORIES "${CLICK_LIBS_DIR}/bsoncxx/include/bsoncxx/v_noabi"
    INTERFACE_COMPILE_DEFINITIONS "BSONCXX_STATIC;BSONCXX_POLY_USE_STD"
)

# bsoncxx depends on libbson
target_link_libraries(mongo::bsoncxx INTERFACE mongo::bson)
target_link_libraries(${PROJECT_NAME} PRIVATE mongo::bsoncxx)
