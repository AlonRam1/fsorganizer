add_library(tuning ${CMAKE_CURRENT_SOURCE_DIR}/tuning.cpp)

target_link_libraries(tuning PRIVATE clusterer)
