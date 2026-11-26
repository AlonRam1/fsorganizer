#pragma once

#include <vector>

std::vector<size_t> cluster_embeddings(
    const std::vector<std::vector<float>>& embeddings,
    double epsilon,
    size_t min_size
);

