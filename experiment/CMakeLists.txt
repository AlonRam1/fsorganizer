add_executable(clusterer_tuning ${CMAKE_CURRENT_SOURCE_DIR}/clusterer_tuning.cpp)

target_link_libraries(clusterer_tuning PRIVATE organizer tuning dataset)
