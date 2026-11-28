add_library(organizer ${CMAKE_CURRENT_SOURCE_DIR}/organizer.cpp)

target_link_libraries(organizer PRIVATE embedder tokenizer namer clusterer)
