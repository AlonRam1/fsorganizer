#include "file_manager.hpp"
#include "organizer.hpp"

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>


void validate_directory(const std::filesystem::path& directory)
{
    if (!std::filesystem::exists(directory))
    {
        throw std::runtime_error(
            "Directory does not exist: " + directory.string()
        );
    }

    if (!std::filesystem::is_directory(directory))
    {
        throw std::runtime_error(
            "Path is not a directory: " + directory.string()
        );
    }
}

//accept a single filename or folder name, not a path
bool is_single_name(const std::string& name)
{
    if (name.empty())
        return false;

    const std::filesystem::path path(name);

    return !path.is_absolute()
        && !path.has_parent_path()
        && path != "."
        && path != ".."
        && path.filename() == path;
}

//read filenames from a directory

std::vector<std::string> list_files(
    const std::filesystem::path& directory)
{
    validate_directory(directory);

    std::vector<std::string> filenames;

    for (const auto& entry : std::filesystem::directory_iterator(directory))
    {
        if (entry.is_regular_file())
        {
            filenames.push_back(
                entry.path().filename().string()
            );
        }
    }

    //consistent ordering makes testing and debugging easier
    std::sort(filenames.begin(), filenames.end());

    return filenames;
}

//organize files using OrganizationResult

void write_files(
    const std::filesystem::path& directory,
    const OrganizationResult& result,
    bool dry_run)
{
    validate_directory(directory);

    std::unordered_set<std::string> seen_sources;
    std::unordered_set<std::string> seen_destinations;

    // Validate the entire plan before making changes
    for (const auto& assignment : result.assignments)
    {
        if (!is_single_name(assignment.filename))
        {
            throw std::runtime_error(
                "Invalid filename: " + assignment.filename
            );
        }

        if (!is_single_name(assignment.folder_name))
        {
            throw std::runtime_error(
                "Invalid folder name: " + assignment.folder_name
            );
        }

        if (!seen_sources.insert(assignment.filename).second)
        {
            throw std::runtime_error(
                "File assigned more than once: "
                + assignment.filename
            );
        }

        const std::filesystem::path source =
            directory / assignment.filename;

        const std::filesystem::path destination_folder =
            directory / assignment.folder_name;

        const std::filesystem::path destination =
            destination_folder / assignment.filename;

        const std::string destination_key =
            destination.lexically_normal().string();

        if (!seen_destinations.insert(destination_key).second)
        {
            throw std::runtime_error(
                "Multiple assignments target: "
                + destination.string()
            );
        }

        if (!std::filesystem::exists(source) || !std::filesystem::is_regular_file(source))
        {
            throw std::runtime_error(
                "Source file does not exist or is not a regular file: "
                + source.string()
            );
        }

        if (std::filesystem::exists(destination_folder)
            && !std::filesystem::is_directory(destination_folder))
        {
            throw std::runtime_error(
                "Destination folder path is not a directory: "
                + destination_folder.string()
            );
        }
    }

    //if dry run, preview the plan without changing the filesystem
    if (dry_run)
    {
        for (const auto& assignment : result.assignments)
        {
            const std::filesystem::path source =
                directory / assignment.filename;

            const std::filesystem::path destination =
                directory / assignment.folder_name
                / assignment.filename;

            std::cout
                << "[DRY RUN] Move: "
                << source.string()
                << " -> "
                << destination.string()
                << '\n';
        }

        std::cout << "Dry run complete. No files were moved.\n";
        return;
    }

    //execute the plan
    for (const auto& assignment : result.assignments)
    {
        const std::filesystem::path source =
            directory / assignment.filename;

        const std::filesystem::path destination_folder =
            directory / assignment.folder_name;

        const std::filesystem::path destination =
            destination_folder / assignment.filename;

        try
        {
			std::filesystem::create_directories(destination_folder);

			std::filesystem::rename(source, destination);

            std::cout
                << "[MOVED] "
                << assignment.filename
                << " -> "
                << assignment.folder_name
                << '\n';
        }
        catch (const std::filesystem::filesystem_error& e)
        {
            throw std::runtime_error(
                "Filesystem operation failed for "
                + assignment.filename + ": " + e.what()
            );
        }
    }
}
