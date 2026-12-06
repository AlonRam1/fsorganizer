add_library(tokenizer ${CMAKE_CURRENT_SOURCE_DIR}/tokenizer.cpp)

target_link_libraries(tokenizer PRIVATE dataset)
