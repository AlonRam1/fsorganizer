#pragma once

#include <llama.h>
#include <vector>
#include <string>

struct embedder 
{
    llama_model* model;
    llama_context* context;
};

embedder* create_embedder(const std::string& model_path);

void free_embedder(embedder* instance);

std::vector<std::vector<float>> generate_embeddings(
    embedder* instance,
    llama_batch& batch,
    size_t sequence_count
);


