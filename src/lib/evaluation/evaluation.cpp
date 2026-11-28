#include "evaluation.hpp"
#include "dataset.hpp"
#include "organizer.hpp"

#include <string>
#include <iostream>
#include <iomanip>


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
		
		float accuracy = (100.0 * correct_predictions / num_of_samples);

		if(print_flag)
		{
			std::cout << "accuracy: "
          		<< accuracy
         	 	<< "%\n";   
		}

		return accuracy;
}

