#include <gtest/gtest.h>

#include "tokenizer.hpp"
#include "embedder.hpp"
#include "clusterer.hpp"
#include "namer.hpp"

#include <cstddef>
#include <iostream>
#include <limits>
#include <string>
#include <unordered_map>
#include <vector>

TEST(PipelineIntegrationTest, FilenamesAreClusteredAndNamed)
{
    //prepare representative input filenames
    const std::vector<std::string> filenames = {
        "January_invoice.pdf",
        "tax_receipt_2025.pdf",
        "annual_budget.xlsx",
        "beach_vacation.jpg",
        "family_photo.jpg",
        "holiday_images.png",
        "main.cpp",
        "debug_compiler.cpp",
        "programming_notes.txt"
    };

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
  	llama_batch batch = create_llama_batch(token_sequences);

	const std::vector<std::vector<float>> embeddings =
		generate_embeddings(
	        instance,
	        batch,
  	      token_sequences.size()
	    );
	
	free_embedder(instance);
	llama_batch_free(batch);

	ASSERT_EQ(embeddings.size(), filenames.size());

	//loop through all the embeddings and verify that each embedded token is 384 dimensions 
	for (const std::vector<float>& embedding : embeddings) {
    EXPECT_EQ(embedding.size(), 384);
	}  

	//cluster the embeddings
    const double epsilon = 7; //OG: 0.8
    const std::size_t min_size = 2;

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

