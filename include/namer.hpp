
#pragma once

#include <cstddef>
#include <string>
#include <vector>

struct named_cluster {
    int cluster_id;
    std::string folder_name;
};

// Kept for compatibility with the original keyword-based namer.
struct naming_rule {
    std::string category;
    std::vector<std::string> keywords;
};

// Assigns a human-readable folder name to each non-noise cluster.
// Uses the local llama.cpp server at 127.0.0.1:8080.
std::vector<named_cluster> name_clusters(
    const std::vector<std::string>& filenames,
    const std::vector<size_t>& labels,
    bool print_results = false
);
