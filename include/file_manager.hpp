#pragma once

#include "organizer.hpp"
#include <string>

#include <filesystem>

void validate_directory(const std::filesystem::path& directory);

bool is_single_name(const std::string& name);

std::vector<std::string> list_files(
    const std::filesystem::path& directory);

void write_files(
    const std::filesystem::path& directory,
    const OrganizationResult& result,
    bool dry_run = true);

