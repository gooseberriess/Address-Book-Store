cmake_minimum_required(VERSION 3.28.3)
project(Project_Address_Book C)
set(CMAKE_C_STANDARD 23)

# List of files excluded from compilation.
SET(EXCLUDE_FILES
        # "main.c"
)

# Add all files in the sources directory to the SOURCE_FILES list.
file(GLOB_RECURSE SOURCE_FILES "sources/*.c")

# Remove the files in EXCLUDE_FILES list from SOURCE_FILES.
foreach(FILE ${EXCLUDE_FILES})
    list(FILTER SOURCE_FILES EXCLUDE REGEX ".+\/${FILE}")
endforeach()

message("The following files were excluded from compilation : ${EXCLUDE_FILES}")
message("The following files were compiled : ${SOURCE_FILES}")

add_executable(Projects_Address_Book ${SOURCE_FILES})

target_compile_options(Projects_Address_Book PRIVATE -Wall -Wextra)
target_link_libraries(Projects_Address_Book PRIVATE m)
target_include_directories(Projects_Address_Book PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/headers)