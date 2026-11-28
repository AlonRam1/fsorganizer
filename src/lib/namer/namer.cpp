#include "namer.hpp"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

std::string lowercase(std::string text)
{
    std::transform(
        text.begin(),
        text.end(),
        text.begin(),
        [](unsigned char character) {
            return static_cast<char>(std::tolower(character));
        }
    );

    return text;
}

std::vector<named_cluster> name_clusters(
    const std::vector<std::string>& filenames,
    const std::vector<size_t>& cluster_labels
) {
    if (filenames.size() != cluster_labels.size()) {
        throw std::invalid_argument(
            "Filename count must match cluster label count"
        );
    }

        const std::vector<naming_rule> rules = {
        {"Finance", {"invoice", "receipt", "tax", "budget", "financial"}},
        {"Photos", {"photo", "vacation", "holiday", "beach", "image"}},
        {"Programming", {"code", "source", "compiler", "debug", "programming"}},
        {"Documents", {"report", "document", "notes", "letter", "summary"}},
        {"Media", {"video", "audio", "music", "podcast", "movie", "media"}},
        {"Work", {"meeting", "project", "presentation", "schedule", "work"}},
        {"Archives", {"archive", "backup", "snapshot", "bundle", "compressed"}},
        {"Uncategorized", {}}
    };

    const size_t noise_label = std::numeric_limits<size_t>::max();

	//create and fill mappings of clusterID:filenames
    std::unordered_map<size_t, std::vector<std::string>> cluster_filenames;

    for (size_t index = 0; index < filenames.size(); index++) {
        if (cluster_labels[index] == noise_label) {
            continue;
        }

        cluster_filenames[cluster_labels[index]].push_back(
            lowercase(filenames[index])
        );
    }


	//assign each cluster a name by counting the amount of matches between each filename and the rules' keywords
    std::vector<named_cluster> results;

    for (const auto& cluster : cluster_filenames) {
        int highest_score = 0;
        std::string best_name = "Uncategorized";

        for (const naming_rule& rule : rules) {
            int score = 0;

            for (const std::string& filename : cluster.second) {
                for (const std::string& keyword : rule.keywords) {
                    if (filename.find(keyword) != std::string::npos) {
                        score++;
                        break;
                    }
                }
            }

            if (score > highest_score) {
                highest_score = score;
                best_name = rule.category;
            }
        }

        named_cluster result;
        result.cluster_id = static_cast<int>(cluster.first);
        result.folder_name = best_name;

        results.push_back(result);
    }

    return results;
}

