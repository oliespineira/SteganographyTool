cmake_minimum_required(VERSION 3.20)

project(SteganographyTool LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(embedding STATIC
    src/embedding.c
)

add_library(encryption STATIC
    src/encryption.c
)

add_library(image_analysis STATIC
    src/image_analysis.c
)


target_link_libraries(image_analysis PRIVATE m)


add_executable(main
    src/main.c
)

target_link_libraries(main PRIVATE
    embedding
    encryption
    image_analysis
    m
)


target_include_directories(embedding PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/lib
    ${CMAKE_CURRENT_SOURCE_DIR}/external
)

target_include_directories(encryption PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/lib
    ${CMAKE_CURRENT_SOURCE_DIR}/external
)

target_include_directories(image_analysis PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/lib
    ${CMAKE_CURRENT_SOURCE_DIR}/external
)

target_include_directories(main PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/lib
    ${CMAKE_CURRENT_SOURCE_DIR}/external
)
