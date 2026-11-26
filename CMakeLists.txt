cmake_minimum_required(VERSION 3.20)
project(fsorganizer)

find_package(llama CONFIG REQUIRED)
find_package(Armadillo CONFIG REQUIRED)

include_directories(${CMAKE_SOURCE_DIR}/include)

add_subdirectory(${CMAKE_SOURCE_DIR}/src/lib/tokenizer)
add_subdirectory(${CMAKE_SOURCE_DIR}/src/lib/embedder)
add_subdirectory(${CMAKE_SOURCE_DIR}/src/lib/clusterer)
add_subdirectory(${CMAKE_SOURCE_DIR}/src/lib/namer)



