cmake_minimum_required(VERSION 3.20)
project(embedder)

add_library(embedder ${CMAKE_CURRENT_SOURCE_DIR}/embedder.cpp)
target_link_libraries(embedder PRIVATE tokenizer)
