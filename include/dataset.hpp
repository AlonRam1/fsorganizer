#pragma once

#include <string>
#include <vector>

struct ExampleDataset
{
    std::vector<std::string> filenames;
    std::vector<std::string> expected_categories;
};

struct ExtensionConfig
{
	std::vector<std::string> descriptions;
	std::vector<std::vector<std::string>> extensions;
};

std::vector<std::string> parse_csv_line(
    const std::string& line
);

ExampleDataset load_dataset(
    const std::string& csv_path
);

ExtensionConfig load_extension_config(
		const std::string& path
);






