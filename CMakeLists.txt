cmake_minimum_required(VERSION 3.20)

project(SteganographyTool LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)


add_library(embedding STATIC
    embedding.c
)

add_library(encryption STATIC
    encryption.c
)


add_executable(main
    main.c
)


target_link_libraries(main PRIVATE
    embedding
    encryption
)


target_include_directories(main PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)
