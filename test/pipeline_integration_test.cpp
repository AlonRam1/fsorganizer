#include "tokenizer.hpp"
#include "embedder.hpp"
#include "clusterer.hpp"
#include "namer.hpp"
#include "dataset.hpp"

#include <gtest/gtest.h>
#include <cstddef>
#include <iostream>
#include <limits>
#include <string>
#include <unordered_map>
#include <vector>

TEST(PipelineIntegrationTest, FilenamesAreClusteredAndNamed)
{
    //prepare representative input filenames
    const std::string dataset_path =
		"data/examples/filename_examples.csv";
	ExampleDataset dataset = load_dataset(dataset_path);
	std::vector<std::string> filenames = dataset.filenames;

	//initialize embedder
	const std::string model_path =
    "models/bge-small-en-v1.5-q4_k_m.gguf";
    embedder* instance = create_embedder(model_path);

	//check that instance and it's fields have been initialized successfully
	ASSERT_NE(instance, nullptr);
	ASSERT_NE(instance->model, nullptr);
	ASSERT_NE(instance->context, nullptr);

    //tokenize the filenames
    const llama_vocab* vocab = llama_model_get_vocab(instance->model);
    ASSERT_NE(vocab, nullptr);
    const std::vector<std::vector<llama_token>> token_sequences =
        tokenize_batch(vocab, filenames);

	//check that the amount of sequences equals to the amount of files given
    ASSERT_EQ(token_sequences.size(), filenames.size());

    //ensure tokenization produced tokens for every filename. report otherwise
    for (const std::vector<llama_token>& tokens : token_sequences) {
        EXPECT_FALSE(tokens.empty());
    }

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
                instance,
                batch,
                batch_sequences.size()
            );

        for (const std::vector<float>& embedding : batch_embeddings)
        {
            embeddings.push_back(embedding);
        }
    }	
	free_embedder(instance);

	ASSERT_EQ(embeddings.size(), filenames.size());

	//loop through all the embeddings and verify that each embedded token is 384 dimensions 
	for (const std::vector<float>& embedding : embeddings) {
    EXPECT_EQ(embedding.size(), 384);
	}  

	//cluster the embeddings
    const double epsilon = 6.3;
    const std::size_t min_size = 4;

    const std::vector<std::size_t> cluster_labels =
        cluster_embeddings(embeddings, epsilon, min_size);

    ASSERT_EQ(cluster_labels.size(), filenames.size());

    //name the resulting clusters.
    const std::vector<named_cluster> named_clusters =
        name_clusters(filenames, cluster_labels);

    //print a readable summary of the actual pipeline results.
    std::unordered_map<std::size_t, std::string> folder_names;

    for (const named_cluster& cluster : named_clusters) {
        folder_names[
            static_cast<std::size_t>(cluster.cluster_id)
        ] = cluster.folder_name;
    }

    const std::size_t noise_label =
        std::numeric_limits<std::size_t>::max();

    std::cout << "\n--- Pipeline Integration Test Results ---\n";

    for (std::size_t index = 0; index < filenames.size(); index++) {
        std::cout << filenames[index] << " -> ";

        if (cluster_labels[index] == noise_label) {
            std::cout << "Noise (no cluster assigned)";
        } else {
            const std::size_t label = cluster_labels[index];

            std::cout << "Cluster " << label << " -> ";

            const auto folder = folder_names.find(label);

            if (folder != folder_names.end()) {
                std::cout << folder->second;
            } else {
                std::cout << "No folder name returned";
            }
        }

        std::cout << '\n';
    }

    std::cout << "------------------------------------------\n";

    // 8. Basic end-to-end result checks.
    EXPECT_FALSE(named_clusters.empty());

    for (const named_cluster& cluster : named_clusters) {
        EXPECT_FALSE(cluster.folder_name.empty());
    }
}

