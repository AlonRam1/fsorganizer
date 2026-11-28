#include "organizer.hpp"
#include "tokenizer.hpp"
#include "embedder.hpp"
#include "clusterer.hpp"
#include "namer.hpp"

#include <cstddef>
#include <string>
#include <vector>
#include <string>

Organizer::Organizer(const std::string& model_path){
	this->emb = create_embedder(model_path);
}

OrganizationResult Organizer::organize_filenames(
            const std::vector<std::string>& filenames,
            OrganizerConfig config
            ){
    //tokenize given filenames
    const llama_vocab* vocab = llama_model_get_vocab(emb->model);
    const std::vector<std::vector<llama_token>> token_sequences =
        tokenize_batch(vocab, filenames);

    //generate embeddings
    llama_batch batch = create_llama_batch(token_sequences);

    const std::vector<std::vector<float>> embeddings =
        generate_embeddings(
            emb,
            batch,
            token_sequences.size()
        );
    llama_batch_free(batch);    

    //cluster embeddings
    const std::vector<std::size_t> cluster_labels =
        cluster_embeddings(embeddings, config.epsilon, config.min_size);

    //name the clusters
    const std::vector<named_cluster> named_clusters =
        name_clusters(filenames, cluster_labels);

    //fit into OrganizationResult
    OrganizationResult result;

    for (std::size_t i = 0; i < filenames.size(); i++)
    {
        const std::size_t cluster_id = cluster_labels[i];
        std::string folder_name = "Uncategorized";

        for (const named_cluster& cluster : named_clusters)
        {
            if (cluster.cluster_id == static_cast<int>(cluster_id))
            {
                folder_name = cluster.folder_name;
                break;
            }
        }

        FileAssignment assignment;
        assignment.filename = filenames[i];
        assignment.folder_name = folder_name;
        assignment.cluster_id = cluster_id;

        result.assignments.push_back(assignment);
    }

    return result;
}
