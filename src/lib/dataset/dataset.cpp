#include "dataset.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <sstream>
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


