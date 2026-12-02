#include "dataset.hpp"
#include "evaluation.hpp"
#include "organizer.hpp"
#include "clusterer.hpp"

#include <iostream>
#include <iomanip>
#include <limits>


int main(int argc, char* argv[])
{
	//silence llama logs
	llama_log_set([](enum ggml_log_level level,
                 const char* text,
                 void* user_data)
	{
    	(void) level;
    	(void) text;
   	    (void) user_data;
	}, nullptr);

    Organizer organizer = Organizer();

    std::vector<double> epsilon_values;

    float min_epsilon = 0.67, max_epsilon = 0.68, increment = 0.0001;
    for (float i = min_epsilon; i <= max_epsilon; i += increment) {
        epsilon_values.push_back(i);
    }

    std::vector<std::size_t> min_size_values;

    std::size_t min_min_size = 2, max_min_size = 3, min_size_increment = 1;
    for (std::size_t i = min_min_size; i <= max_min_size; i += min_size_increment) {
        min_size_values.push_back(i);
    }

    if (argc > 1)
    {
        ExampleDataset dataset = load_dataset(argv[1]);
        std::vector<std::vector<float>> embeddings = organizer.organize_filenames(dataset.filenames);

        std::cout << std::fixed << std::setprecision(4);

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

                std::vector<std::size_t> assignments =
                    cluster_embeddings(embeddings, epsilon, min_size);

                double ari = adjusted_rand_index(
                    dataset.expected_categories,
                    assignments
                );

                std::size_t noise_count = 0;
                for (std::size_t i = 0; i < assignments.size(); i++)
                {
                    if (assignments[i] == std::numeric_limits<std::size_t>::max())
                    {
                        noise_count++;
                    }
                }

                float accuracy = get_organizer_accuracy_from_embeddings(
                    false,
                    argv[1],
                    embeddings,
                    config
                );

                std::cout << "epsilon: " << epsilon
                          << " | min_size: " << min_size
                          << " | ARI: " << ari
                          << " | noise: " << noise_count
                          << " | accuracy: " << accuracy
                          << "%\n";
            }
        }
    }
    else
    {
		std::string path = "data/examples/filename_examples.csv";
        ExampleDataset dataset = load_dataset(path);
        std::vector<std::vector<float>> embeddings = organizer.organize_filenames(dataset.filenames);

        std::cout << std::fixed << std::setprecision(4);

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

                std::vector<std::size_t> assignments =
                    cluster_embeddings(embeddings, epsilon, min_size);

                double ari = adjusted_rand_index(
                    dataset.expected_categories,
                    assignments
                );

                std::size_t noise_count = 0;
                for (std::size_t i = 0; i < assignments.size(); i++)
                {
                    if (assignments[i] == std::numeric_limits<std::size_t>::max())
                    {
                        noise_count++;
                    }
                }

                float accuracy = get_organizer_accuracy_from_embeddings(
                    false,
                    path,
                    embeddings,
                    config
                );

                std::cout << "epsilon: " << epsilon
                          << " | min_size: " << min_size
                          << " | ARI: " << ari
                          << " | noise: " << noise_count
                          << " | accuracy: " << accuracy
                          << "%\n";
            }
        }
    }

    return 0;
}
