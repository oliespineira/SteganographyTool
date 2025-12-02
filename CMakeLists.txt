cmake_minimum_required(VERSION 3.20)

project(SteganographyTool_Stage2 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Add math library flag for Linux/Unix
if(UNIX AND NOT APPLE)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -lm")
endif()

# Create static libraries
add_library(embedding STATIC
    embedding.c
)

add_library(encryption STATIC
    encryption.c
)

add_library(image_analysis STATIC
    image_analysis.c
)

# Link math library to image_analysis (for sqrt, etc.)
target_link_libraries(image_analysis PRIVATE m)

# Create main executable
add_executable(main
    main.c
)

# Link all libraries to main
target_link_libraries(main PRIVATE
    embedding
    encryption
    image_analysis
    m
)

# Include current directory for headers
target_include_directories(main PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)