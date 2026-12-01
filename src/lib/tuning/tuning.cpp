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
	//create vectors containing the different values for the parameter sweep
    std::vector<double> epsilon_values;

    float min_epsilon = 0.6, max_epsilon = 0.8, increment = 0.01;
    for (float i = min_epsilon; i <= max_epsilon; i += increment) {
        epsilon_values.push_back(i);
    }

    std::vector<std::size_t> min_size_values;

    std::size_t min_min_size = 2.0, max_min_size = 10.0, min_size_increment = 1;
    for (std::size_t i = min_min_size; i <= max_min_size; i += min_size_increment) {
        min_size_values.push_back(i);
    }

    std::vector<SweepResult> results;

    const std::size_t noise_label =
        std::numeric_limits<std::size_t>::max();

    //generate embeddings once (to avoid bottleneck)
    const std::vector<std::vector<float>> embeddings =
        organizer.organize_filenames(filenames);

    //run hyperparameter sweep
    for (std::size_t epsilon_index = 0;
         epsilon_index < epsilon_values.size();
         epsilon_index++)
    {
        const double epsilon = epsilon_values[epsilon_index];

        for (std::size_t min_size_index = 0;
             min_size_index < min_size_values.size();
             min_size_index++)
        {
            const std::size_t min_size =
                min_size_values[min_size_index];

            OrganizerConfig config;
            config.epsilon = epsilon;
            config.min_size = min_size;

            OrganizationResult organization =
                organizer.organize_embeddings(
                    embeddings, filenames, config
                );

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
