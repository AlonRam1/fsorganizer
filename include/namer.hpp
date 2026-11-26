#pragma once

#include <string>
#include <vector>

struct named_cluster {
    int cluster_id;
    std::string folder_name;
};

struct naming_rule {
    std::string category;
    std::vector<std::string> keywords;
};

std::vector<named_cluster> name_clusters(
    const std::vector<std::string>& filenames,
    const std::vector<size_t>& cluster_labels
);


