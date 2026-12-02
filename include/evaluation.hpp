#pragma once

#include "organizer.hpp"

#include <string>
#include <vector>

float get_organizer_accuracy(bool print_flag = false,
		std::string path = "data/examples/filename_examples.csv");



float get_organizer_accuracy_from_embeddings(
    const bool print_flag,
    const std::string& path,
    const std::vector<std::vector<float>>& embeddings,
    OrganizerConfig config
);

double adjusted_rand_index(
    const std::vector<std::string>& expected,
    const std::vector<std::size_t>& predicted
);


