#pragma once

#include <cstddef>
#include <vector>

struct SweepResult
{
    double epsilon;
    std::size_t min_size;
    std::size_t cluster_count;
    std::size_t noise_count;
};

std::vector<SweepResult> run_parameter_sweep(
    const std::vector<std::vector<float>>& embeddings
);

