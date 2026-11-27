#include "tuning.hpp"
#include "clusterer.hpp"

#include <iostream>
#include <limits>
#include <set>
#include <stdexcept>
#include <vector>

std::vector<SweepResult> run_parameter_sweep(
    const std::vector<std::vector<float>>& embeddings
)
{
    const std::vector<double> epsilon_values = {
        1.0, 2.0, 3.0, 4.0, 5.0,
        6.0, 7.0, 8.0, 9.0, 10.0
    };

    const std::vector<std::size_t> min_size_values = {
        2, 3, 4
    };

    std::vector<SweepResult> results;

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

            const std::vector<std::size_t> labels =
                cluster_embeddings(
                    embeddings,
                    epsilon,
                    min_size
                );

            if (labels.size() != embeddings.size())
            {
                throw std::runtime_error(
                    "Cluster label count does not match embedding count"
                );
            }

            // mlpack DBSCAN commonly uses SIZE_MAX for noise.
            // Verify this convention against your installed mlpack version.
            const std::size_t noise_label =
                std::numeric_limits<std::size_t>::max();

            std::set<std::size_t> cluster_ids;
            std::size_t noise_count = 0;

            for (std::size_t label_index = 0;
                 label_index < labels.size();
                 label_index++)
            {
                if (labels[label_index] == noise_label)
                {
                    noise_count++;
                }
                else
                {
                    cluster_ids.insert(labels[label_index]);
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

