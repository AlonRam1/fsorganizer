#include "organizer.hpp"
#include "dataset.hpp"
#include "tuning.hpp"

#include <string>
#include <vector>

int main()
{
    const std::string model_path =
        "models/bge-small-en-v1.5-q4_k_m.gguf";

    const std::string dataset_path =
  		"data/examples/filename_examples.csv";
    
	const ExampleDataset dataset = load_dataset(dataset_path);

	Organizer organizer(model_path);

	const std::vector<SweepResult> results =
    	run_parameter_sweep(organizer, dataset.filenames);

    return 0;
}
