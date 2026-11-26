add_executable(pipeline_integration_test
    pipeline_integration_test.cpp
)

target_link_libraries(pipeline_integration_test
    PRIVATE
    GTest::gtest_main
    tokenizer
    embedder
    clusterer
    namer
    llama
)

include(GoogleTest)

gtest_discover_tests(pipeline_integration_test
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

