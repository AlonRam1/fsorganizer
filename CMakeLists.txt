cmake_minimum_required(VERSION 3.20)
project(fsorganizer)

find_package(llama CONFIG REQUIRED)
find_package(Armadillo CONFIG REQUIRED)
find_package(GTest REQUIRED)

enable_testing()

include_directories(${CMAKE_SOURCE_DIR}/include)

add_executable(main src/app/main.cpp)
target_link_libraries(main PRIVATE organizer file_manager)

add_subdirectory(src/lib/tokenizer)
add_subdirectory(src/lib/embedder)
add_subdirectory(src/lib/clusterer)
add_subdirectory(src/lib/namer)
add_subdirectory(src/lib/dataset)
add_subdirectory(src/lib/tuning)
add_subdirectory(src/lib/organizer)
add_subdirectory(src/lib/evaluation)
add_subdirectory(src/lib/file_manager)
add_subdirectory(experiment)
add_subdirectory(test)



