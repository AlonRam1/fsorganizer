add_library(evaluation evaluation.cpp)

target_link_libraries(evaluation PRIVATE dataset organizer)
