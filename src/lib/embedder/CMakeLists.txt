add_library(embedder ${CMAKE_CURRENT_SOURCE_DIR}/embedder.cpp)

target_link_libraries(embedder PUBLIC llama)
