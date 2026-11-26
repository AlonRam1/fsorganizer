#include "clusterer.hpp"

#include <mlpack.hpp>
#include <armadillo>
#include <stdexcept>
#include <vector>
#include <cstddef>

std::vector<size_t> cluster_embeddings(
    const std::vector<std::vector<float>>& embeddings,
    double epsilon,
    size_t min_size
) {
	//check for invalid or empty inputs
    if (embeddings.empty()) {
        return {};
    }

    if (epsilon <= 0.0) {
        throw std::invalid_argument("Epsilon must be positive");
    }

    if (min_size == 0) {
        throw std::invalid_argument("Minimum cluster size must be positive");
    }

	
    const size_t dimensions = embeddings[0].size();
    const size_t point_count = embeddings.size();

    if (dimensions == 0) {
        throw std::invalid_argument("Embeddings must not be empty");
    }

    //mlpack expects a matrix with one data point per column.
    arma::mat dataset(dimensions, point_count);

	//copy given embedding into armadillo matrix (needed for mlpack)
    for (size_t point_index = 0;
         point_index < point_count;
         point_index++) {

        if (embeddings[point_index].size() != dimensions) {
            throw std::invalid_argument(
                "All embeddings must have the same dimensions"
            );
        }

        for (size_t dimension_index = 0;
             dimension_index < dimensions;
             dimension_index++) {

            dataset(dimension_index, point_index) =
                embeddings[point_index][dimension_index];
        }
    }

    //run DBSCAN and obtain one assignment per data point.
    mlpack::DBSCAN<> dbscan(epsilon, min_size);

    arma::Row<size_t> assignments;

    dbscan.Cluster(dataset, assignments);

    //convert Armadillo's assignment row into a standard C++ vector.
    std::vector<size_t> cluster_labels(
        assignments.begin(),
        assignments.end()
    );

    return cluster_labels;
}

