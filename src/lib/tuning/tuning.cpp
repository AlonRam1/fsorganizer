#include "tuning.hpp"

#include <iostream>
#include <limits>
#include <set>
#include <stdexcept>
#include <vector>

std::vector<SweepResult> run_parameter_sweep(
    Organizer& organizer,
    const std::vector<std::string>& filenames
)
{
    const std::vector<double> epsilon_values = {
    6.0, 6.1, 6.2, 6.3, 6.4,
    6.5, 6.6, 6.7, 6.8, 6.9,
    7.0, 7.1, 7.2, 7.3, 7.4,
    7.5, 7.6, 7.7, 7.8, 7.9,
    8.0
	};

    const std::vector<std::size_t> min_size_values = {
        2, 3, 4
    };

    std::vector<SweepResult> results;


    const std::size_t noise_label =
        std::numeric_limits<std::size_t>::max();

	//generate embeddings once (to avoid bottleneck)
	const std::vector<std::vector<float>> embeddings =
                organizer.organize_filenames(filenames); 

	//run hyperparameter sweeping
    for (std::size_t epsilon_index = 0;
         epsilon_index < epsilon_values.size();
         epsilon_index++)
    {
        const double epsilon = epsilon_values[epsilon_index];

        for (std::size_t min_size_index = 0;
             min_size_index < min_size_values.size();
             min_size_index++)
        {

			//for every combination of epsilon and min_size:
			//1. cluster the embeddings
			//2. construct a SweepResult object and push it into the results vector
			//
            const std::size_t min_size =
                min_size_values[min_size_index];

            OrganizerConfig config;
            config.epsilon = epsilon;
            config.min_size = min_size;


			OrganizationResult organization = organizer.organize_embeddings(embeddings, filenames, config);
            
            if (organization.assignments.size() != filenames.size())
            {
                throw std::runtime_error(
                    "Assignment count does not match filename count"
                );
            }

            std::set<std::size_t> cluster_ids;
            std::size_t noise_count = 0;

            for (std::size_t assignment_index = 0;
                 assignment_index < organization.assignments.size();
                 assignment_index++)
            {
                const std::size_t cluster_id =
                    organization.assignments[assignment_index].cluster_id;

                if (cluster_id == noise_label)
                {
                    noise_count++;
                }
                else
                {
                    cluster_ids.insert(cluster_id);
                }
            }

            SweepResult result;
            result.epsilon = epsilon;
            result.min_size = min_size;
            result.cluster_count = cluster_ids.size();
            result.noise_count = noise_count;

            results.push_back(result);

            std::cout
                << "epsilon = " << epsilon
                << ", min_size = " << min_size
                << ", clusters = " << result.cluster_count
                << ", noise = " << result.noise_count
                << '\n';
        }
    }

    return results;
}
