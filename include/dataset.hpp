#pragma once

#include <string>
#include <vector>

struct ExampleDataset
{
    std::vector<std::string> filenames;
    std::vector<std::string> expected_categories;
};

std::vector<std::string> parse_csv_line(
    const std::string& line
);

ExampleDataset load_dataset(
    const std::string& csv_path
);




