#include "organizer.hpp"
#include "tokenizer.hpp"
#include "embedder.hpp"
#include "clusterer.hpp"
#include "namer.hpp"

#include <cstddef>
#include <string>
#include <vector>
#include <string>
#include <cmath>

Organizer::Organizer(const std::string& model_path){
	this->emb = create_embedder(model_path);
}

OrganizerConfig::OrganizerConfig(double epsilon, std::size_t min_size)
{
	this->epsilon = epsilon;
	this->min_size = min_size;
}

//run organizer pipeline from start (raw filenames) to finish (OrganizationResult object)
OrganizationResult Organizer::organize(
            const std::vector<std::string>& filenames,
            OrganizerConfig config
            ){
    //tokenize given filenames
    const llama_vocab* vocab = llama_model_get_vocab(emb->model);
    const std::vector<std::vector<llama_token>> token_sequences =
        tokenize_batch(vocab, filenames);

    //generate embeddings
 	std::vector<std::vector<float>> embeddings;

    for (std::size_t i = 0; i < token_sequences.size(); i += 16)
    {
      	std::vector<std::vector<llama_token>> batch_sequences;

      	for (std::size_t j = i;
         	j < i + 16 && j < token_sequences.size();
            j++)
      	{
           batch_sequences.push_back(token_sequences[j]);
      	}

      	llama_batch batch = create_llama_batch(batch_sequences);

 	  	const std::vector<std::vector<float>> batch_embeddings =
   	  	generate_embeddings(
      		emb,
        	batch,
      		batch_sequences.size()
    	);

    	llama_batch_free(batch);

		//push embeddings from current batch into embeddings vector
    	for (const std::vector<float>& embedding : batch_embeddings)
    	{
    		embeddings.push_back(embedding);
    	}
   	}   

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
        std::string folder_name;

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

OrganizationResult Organizer::organize(
            const std::vector<std::string>& filenames
            ){
    //tokenize given filenames
    const llama_vocab* vocab = llama_model_get_vocab(emb->model);
    const std::vector<std::vector<llama_token>> token_sequences =
        tokenize_batch(vocab, filenames);

    //generate embeddings
 	std::vector<std::vector<float>> embeddings;

    for (std::size_t i = 0; i < token_sequences.size(); i += 16)
    {
      	std::vector<std::vector<llama_token>> batch_sequences;

      	for (std::size_t j = i;
         	j < i + 16 && j < token_sequences.size();
            j++)
      	{
           batch_sequences.push_back(token_sequences[j]);
      	}

      	llama_batch batch = create_llama_batch(batch_sequences);

 	  	const std::vector<std::vector<float>> batch_embeddings =
   	  	generate_embeddings(
      		emb,
        	batch,
      		batch_sequences.size()
    	);

    	llama_batch_free(batch);

		//push embeddings from current batch into embeddings vector
    	for (const std::vector<float>& embedding : batch_embeddings)
    	{
    		embeddings.push_back(embedding);
    	}
   	}

	double epsilon = 0.8755 * std::pow(
        static_cast<double>(filenames.size()) / 12.0, -0.1089);
	OrganizerConfig config(epsilon, 2);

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
        std::string folder_name;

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


//run organization pipeline from the clustering stage to the end of it (OrganizationResult object)
OrganizationResult Organizer::organize_embeddings(
				 	std::vector<std::vector<float>> embeddings,
					const std::vector<std::string>& filenames,
					OrganizerConfig config
		){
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
        std::string folder_name;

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

OrganizationResult Organizer::organize_embeddings(
				 	std::vector<std::vector<float>> embeddings,
					const std::vector<std::string>& filenames
		){

	double epsilon = 0.8755 * std::pow(
        static_cast<double>(filenames.size()) / 12.0, -0.1089);
	OrganizerConfig config(epsilon, 2);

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
        std::string folder_name;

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


//run organization pipeline from the start (raw filenames) to the embedding stage
std::vector<std::vector<float>> Organizer::organize_filenames(
				const std::vector<std::string>& filenames
				){
	//tokenize given filenames
    const llama_vocab* vocab = llama_model_get_vocab(emb->model);
    const std::vector<std::vector<llama_token>> token_sequences =
        tokenize_batch(vocab, filenames);

    //generate embeddings
 	std::vector<std::vector<float>> embeddings;

    for (std::size_t i = 0; i < token_sequences.size(); i += 16)
    {
      	std::vector<std::vector<llama_token>> batch_sequences;

      	for (std::size_t j = i;
         	j < i + 16 && j < token_sequences.size();
            j++)
      	{
           batch_sequences.push_back(token_sequences[j]);
      	}

      	llama_batch batch = create_llama_batch(batch_sequences);

 	  	const std::vector<std::vector<float>> batch_embeddings =
   	  	generate_embeddings(
      		emb,
        	batch,
      		batch_sequences.size()
    	);

    	llama_batch_free(batch);

    	for (const std::vector<float>& embedding : batch_embeddings)
    	{
    		embeddings.push_back(embedding);
    	}
   	}   
	return embeddings;
}





