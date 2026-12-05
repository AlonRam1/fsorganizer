#include "dataset.hpp"

#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>


std::vector<std::string> parse_csv_line(
    const std::string& line
)
{
    std::vector<std::string> fields;
    std::string field;
    bool inside_quotes = false;

    for (std::size_t i = 0; i < line.size(); i++)
    {
        const char character = line[i];

        if (character == '"')
        {
            if (inside_quotes &&
                i + 1 < line.size() &&
                line[i + 1] == '"')
            {
                field += '"';
                i++;
            }
            else
            {
                inside_quotes = !inside_quotes;
            }
        }
        else if (character == ',' && !inside_quotes)
        {
            fields.push_back(field);
            field.clear();
        }
        else
        {
            field += character;
        }
    }

    if (inside_quotes)
    {
        throw std::runtime_error(
            "Invalid CSV: unclosed quotation mark"
        );
    }

    fields.push_back(field);

    return fields;
}

ExampleDataset load_dataset(
    const std::string& csv_path
)
{
    std::ifstream input_file(csv_path);

    if (!input_file.is_open())
    {
        throw std::runtime_error(
            "Could not open dataset: " + csv_path
        );
    }

    std::string header;

    if (!std::getline(input_file, header))
    {
        throw std::runtime_error(
            "Dataset is empty: " + csv_path
        );
    }

    if (header == "filename,expected_category\r")
    {
        header = "filename,expected_category";
    }

    if (header != "filename,expected_category")
    {
        throw std::runtime_error(
            "Unexpected CSV header. Expected: "
            "filename,expected_category"
        );
    }

    ExampleDataset dataset;
    std::string line;
    std::size_t line_number = 1;

    while (std::getline(input_file, line))
    {
        line_number++;

        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        if (line.empty())
        {
            continue;
        }

        const std::vector<std::string> fields =
            parse_csv_line(line);

        if (fields.size() != 2)
        {
            throw std::runtime_error(
                "Expected two columns on CSV line " +
                std::to_string(line_number)
            );
        }

        if (fields[0].empty() || fields[1].empty())
        {
            throw std::runtime_error(
                "Empty filename or category on CSV line " +
                std::to_string(line_number)
            );
        }

        dataset.filenames.push_back(fields[0]);
        dataset.expected_categories.push_back(fields[1]);
    }

    if (dataset.filenames.empty())
    {
        throw std::runtime_error(
            "Dataset contains no examples"
        );
    }

    return dataset;
}

ExtensionConfig load_extension_config(const std::string& path)
{
    // Open file from given path
    std::ifstream input_file(path);

    if (!input_file.is_open())
    {
        throw std::runtime_error(
            "Could not open config file: " + path
        );
    }

    // Parse descriptions and extensions into respective vectors
    std::string line;
    std::size_t line_number = 0;

    std::vector<std::string> descriptions;
    std::vector<std::vector<std::string>> extensions;

    while (std::getline(input_file, line))
    {
        ++line_number;

        // Find the '=' separating the description and extensions
        const std::size_t separator = line.find('=');

        if (separator == std::string::npos)
        {
            throw std::runtime_error(
                "Invalid config format at line " +
                std::to_string(line_number)
            );
        }

        // Extract the description and extension list
        std::string description = line.substr(0, separator);
        std::string extension_list = line.substr(separator + 1);

        // Trim whitespace from the description
        const std::size_t desc_start =
            description.find_first_not_of(" \t\r\n");
        const std::size_t desc_end =
            description.find_last_not_of(" \t\r\n");

        if (desc_start == std::string::npos)
        {
            throw std::runtime_error(
                "Empty description at line " +
                std::to_string(line_number)
            );
        }

        description = description.substr(
            desc_start, desc_end - desc_start + 1
        );

        // Split extensions using commas
        std::istringstream stream(extension_list);
        std::string extension;
        std::vector<std::string> line_extensions;

        while (std::getline(stream, extension, ','))
        {
            // Trim whitespace around each extension
            const std::size_t start =
                extension.find_first_not_of(" \t\r\n");

            if (start == std::string::npos)
                continue;

            const std::size_t end =
                extension.find_last_not_of(" \t\r\n");

            extension = extension.substr(start, end - start + 1);

            line_extensions.push_back(extension);
        }

        if (line_extensions.empty())
        {
            throw std::runtime_error(
                "No extensions found at line " +
                std::to_string(line_number)
            );
        }

        descriptions.push_back(description);
        extensions.push_back(std::move(line_extensions));
    }

    // Construct config object and return it
    return ExtensionConfig{
        std::move(descriptions),
        std::move(extensions)
    };
}


