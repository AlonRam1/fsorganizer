#pragma once

#include "embedder.hpp"

#include <vector>
#include <string>

struct FileAssignment
{
    std::string filename;
    std::string folder_name;
    std::size_t cluster_id;
};

struct OrganizationResult
{
    std::vector<FileAssignment> assignments;
};

struct OrganizerConfig
{
    double epsilon;
    std::size_t min_size;

	OrganizerConfig(double epsilon = 0.8755, std::size_t min_size = 2);
};

class Organizer
{
	private:
		embedder* emb;

	public:
		Organizer(const std::string& model_path = "models/bge-small-en-v1.5-q4_k_m.gguf");

		OrganizationResult organize(
			const std::vector<std::string>& filenames,
			OrganizerConfig config
			);

		OrganizationResult organize(
			const std::vector<std::string>& filenames
			);


		OrganizationResult organize_embeddings(
				 	std::vector<std::vector<float>> embeddings,
					const std::vector<std::string>& filenames,
					OrganizerConfig config
		);

		OrganizationResult organize_embeddings(
				 	std::vector<std::vector<float>> embeddings,
					const std::vector<std::string>& filenames
		);

		std::vector<std::vector<float>> organize_filenames(
				const std::vector<std::string>& filenames
				);


};
