add_executable(pipeline_integration_test
    pipeline_integration_test.cpp
)

add_executable(clustering_test clustering_test.cpp)

target_link_libraries(pipeline_integration_test PRIVATE GTest::gtest_main tokenizer embedder clusterer namer llama dataset)

target_link_libraries(clustering_test PRIVATE GTest::gtest_main tokenizer embedder clusterer namer llama dataset)


include(GoogleTest)

gtest_discover_tests(pipeline_integration_test
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

gtest_discover_tests(clustering_test
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

