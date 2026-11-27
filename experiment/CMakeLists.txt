add_executable(parameter_sweep parameter_sweep.cpp)

target_link_libraries(parameter_sweep
    PRIVATE
    tokenizer
    embedder
    clusterer
    llama
)
