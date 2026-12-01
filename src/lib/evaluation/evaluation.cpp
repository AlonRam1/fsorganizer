#include "evaluation.hpp"
#include "dataset.hpp"
#include "organizer.hpp"

#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>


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
             		<< std::setw(20) << "Prediction"
         	     	<< "Label\n";
		
    		std::cout << std::string(80, '-') << "\n";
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
                  << std::setw(20) << "Prediction"
                  << "Label\n";

        std::cout << std::string(80, '-') << "\n";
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
