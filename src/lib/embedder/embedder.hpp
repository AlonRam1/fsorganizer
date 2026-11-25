
#ifndef EMBEDDER_HPP
#define EMBEDDER_HPP

#include <llama.h>

#include <string>

struct embedder 
{
    llama_model* model;
    llama_context* context;
};

embedder* create_embedder(const std::string& model_path);

void free_embedder(embedder* instance);

#endif

