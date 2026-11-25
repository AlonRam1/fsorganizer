
#include "embedder.hpp"

#include <stdexcept>
#include <string>

embedder* create_embedder(const std::string& model_path)
{
    llama_model_params model_params = llama_model_default_params();

    llama_model* model = llama_model_load_from_file(
        model_path.c_str(),
        model_params
    );

    if (model == nullptr) {
        throw std::runtime_error("Failed to load embedding model");
    }

    llama_context_params context_params = llama_context_default_params();

    context_params.embeddings = true; //this flag controls whether the model outputs the embeddings, or pipes the output to a word-prediction mechanism (provided by llama)
    context_params.pooling_type = LLAMA_POOLING_TYPE_CLS; 

    llama_context* context = llama_init_from_model(
        model,
        context_params
    );

    if (context == nullptr) {
        llama_model_free(model);
        throw std::runtime_error("Failed to initialize embedding context");
    }

    embedder* instance = new embedder;
    instance->model = model;
    instance->context = context;

    return instance;
}

void free_embedder(embedder* instance)
{
    if (instance == nullptr) {
        return;
    }

    llama_free(instance->context);
    llama_model_free(instance->model);

    delete instance;
}

