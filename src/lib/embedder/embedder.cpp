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
	context_params.n_seq_max = 16; //change context parameters to support multiple sequences per batch (for embedding multiple sequences per transformer run)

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


std::vector<std::vector<float>> generate_embeddings(
    embedder* instance,
    llama_batch& batch,
    size_t sequence_count
) {
    int result = llama_encode(instance->context, batch); //run the batch through the model

    if (result != 0) {
    	throw std::runtime_error(
        	"Failed to encode token batch. Error code: "
        	+ std::to_string(result)
    	);
	}
    std::vector<std::vector<float>> embeddings;

	//loop through all sequences, get their respective embeddings, and push them into the returned embeddings vector
    for (size_t sequence_index = 0;
         sequence_index < sequence_count;
         sequence_index++) {

        float* embedding = llama_get_embeddings_seq( //llama_get_embeddigns_seq() return a pointer to the first item in a float array
            instance->context,
            static_cast<llama_seq_id>(sequence_index) 
        );

        if (embedding == nullptr) {
            throw std::runtime_error(
                "Failed to retrieve sequence embedding"
            );
        }

        std::vector<float> sequence_embedding(
            embedding,
            embedding + 384
        );

        embeddings.push_back(sequence_embedding);
    }

    return embeddings;
}


