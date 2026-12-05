#include "evaluation.hpp"
#include "dataset.hpp"
#include "organizer.hpp"

#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <map>
#include <limits>

float get_organizer_accuracy(bool print_flag, std::string path)
{
    	// run organizer on dataset
    	ExampleDataset dataset = load_dataset(path);

    	Organizer organizer = Organizer();
    	OrganizationResult result = organizer.organize(dataset.filenames);

		//compare results to correct label
		if(print_flag)
		{
    		std::cout << "--------- EXPERIMENT RESULTS ---------\n\n";

    		std::cout << std::left
              		<< std::setw(45) << "Filename"
             		<< std::setw(12) << "Cluster ID"
             		<< std::setw(20) << "Prediction"
         	     	<< "Label\n";
		
    		std::cout << std::string(97, '-') << "\n";
		}	

		//evaluate number of correct predictions
    	int num_of_samples = dataset.filenames.size();
    	int correct_predictions = 0;

    	for (int i = 0; i < num_of_samples; i++)
    	{
        	std::string actual_prediction = result.assignments[i].folder_name;

        	if (actual_prediction == dataset.expected_categories[i])
            	correct_predictions++;

			if(print_flag)
			{
        		std::cout << std::left
                  		<< std::setw(45) << dataset.filenames[i]
						<< std::setw(12)
						<< (result.assignments[i].cluster_id == std::numeric_limits<std::size_t>::max()
    					? "Noise"
    					: std::to_string(result.assignments[i].cluster_id))
                	  	<< std::setw(20) << actual_prediction
             	     	<< dataset.expected_categories[i] << "\n";
			}
    	}
		
		//print final results
		float accuracy = (100.0 * correct_predictions / num_of_samples);

		if(print_flag)
		{
			std::cout << "accuracy: "
          		<< accuracy
         	 	<< "%\n";   
		}

		return accuracy;
}


float get_organizer_accuracy_from_embeddings(
    const bool print_flag,
    const std::string& path,
    const std::vector<std::vector<float>>& embeddings,
    OrganizerConfig config
)
{
	//load the dataset to get the correct labels
    ExampleDataset dataset = load_dataset(path);

    if (embeddings.size() != dataset.filenames.size())
    {
        throw std::invalid_argument(
            "Embedding count must match filename count"
        );
    }

	//cluster and name the embeddings (using the organizer library)
    Organizer organizer;
    OrganizationResult result = organizer.organize_embeddings(
        embeddings,
        dataset.filenames,
        config
    );

    if (print_flag)
    {
        std::cout << "--------- EXPERIMENT RESULTS ---------\n\n";

        std::cout << std::left
                  << std::setw(45) << "Filename"
                  << std::setw(12) << "Cluster ID"
                  << std::setw(20) << "Prediction"
                  << "Label\n";

        std::cout << std::string(97, '-') << "\n";
    }

	//evaluate number of correct predictions
    int num_of_samples = static_cast<int>(dataset.filenames.size());
    int correct_predictions = 0;

    for (int i = 0; i < num_of_samples; i++)
    {
        std::string actual_prediction = result.assignments[i].folder_name;

        if (actual_prediction == dataset.expected_categories[i])
        {
            correct_predictions++;
        }

        if (print_flag)
        {
            std::cout << std::left
                      << std::setw(45) << dataset.filenames[i]
					  << std::setw(12)
					  << (result.assignments[i].cluster_id == std::numeric_limits<std::size_t>::max()
    				  ? "Noise"
    				  : std::to_string(result.assignments[i].cluster_id))
                      << std::setw(20) << actual_prediction
                      << dataset.expected_categories[i] << "\n";
        }
    }

	//print results
    float accuracy = 0.0f;

    if (num_of_samples > 0)
    {
        accuracy = 100.0f * correct_predictions / num_of_samples;
    }

    if (print_flag)
    {
        std::cout << "accuracy: " << accuracy << "%\n";
    }

    return accuracy;
}

double adjusted_rand_index(
    const std::vector<std::string>& expected,
    const std::vector<std::size_t>& predicted)
{
    if (expected.size() != predicted.size())
        return 0.0;

    const std::size_t noise = std::numeric_limits<std::size_t>::max();

    std::map<std::string, std::size_t> expected_counts;
    std::map<std::size_t, std::size_t> cluster_counts;
    std::map<std::pair<std::string, std::size_t>, std::size_t> counts;

    std::size_t n = 0;

    for (std::size_t i = 0; i < expected.size(); ++i)
    {
        if (predicted[i] == noise)
            continue;

        expected_counts[expected[i]]++;
        cluster_counts[predicted[i]]++;
        counts[{expected[i], predicted[i]}]++;
        n++;
    }

    if (n < 2)
        return 0.0;

    double index = 0.0;
    double expected_sum = 0.0;
    double cluster_sum = 0.0;

    for (const auto& entry : counts)
    {
        double count = entry.second;
        index += count * (count - 1.0) / 2.0;
    }

    for (const auto& entry : expected_counts)
    {
        double count = entry.second;
        expected_sum += count * (count - 1.0) / 2.0;
    }

    for (const auto& entry : cluster_counts)
    {
        double count = entry.second;
        cluster_sum += count * (count - 1.0) / 2.0;
    }

    double total_pairs = n * (n - 1.0) / 2.0;
    double expected_index = expected_sum * cluster_sum / total_pairs;
    double max_index = (expected_sum + cluster_sum) / 2.0;
    double denominator = max_index - expected_index;

    if (denominator == 0.0)
        return 1.0;

    return (index - expected_index) / denominator;
}
