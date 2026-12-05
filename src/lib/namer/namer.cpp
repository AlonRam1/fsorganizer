
#include "namer.hpp"
#include "httplib.h"
#include "nlohmann/json.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <map>

std::vector<named_cluster> name_clusters(
    const std::vector<std::string>& filenames,
    const std::vector<size_t>& labels,
    bool print_results)
{
    std::vector<named_cluster> results;

    // Group filenames by cluster number.
    std::map<size_t, std::vector<std::string>> clusters;

    for (size_t i = 0; i < filenames.size(); i++)
    {
        if (labels[i] != SIZE_MAX)
        {
            clusters[labels[i]].push_back(filenames[i]);
        }
    }

    // Build the prompt.
    

	

	std::string prompt =
    "You will receive multiple clusters of filenames. Each cluster must "
    "receive one descriptive folder name.\n"
    "\n"
    "Rules:\n"
    "give each cluster one name.\n"
    "- Use 1-3 words.\n"
    "- Infer the dominant category or purpose from the filenames.\n"
    "- Consider filename meanings, file extensions, and shared themes.\n"  
    "- Do not let one or two unusual filenames determine the entire name.\n"
    "\n"
    "Return ONLY one valid JSON object with this exact structure:\n"
    "{\n"
    "  \"clusters\": [\n"
    "    {\"cluster_id\": 0, \"folder_name\": \"Finance\"},\n"
    "    {\"cluster_id\": 1, \"folder_name\": \"Archives\"}\n"
    "  ]\n"
    "}\n"
    "\n"  
    "Do not include Markdown, explanations, or any text outside the JSON.\n"
    "\n";
        
    for (std::map<size_t, std::vector<std::string>>::iterator it = clusters.begin();
         it != clusters.end(); it++)
    {
        prompt += "Cluster " + std::to_string(it->first) + ":\n";

        for (size_t i = 0; i < it->second.size() && i < 20; i++)
        {
            prompt += it->second[i] + "\n";
        }

        prompt += "\n";
    }

    // Build the JSON request.
    nlohmann::json request;
    request["model"] = "local-model";
    request["messages"] = nlohmann::json::array();

    nlohmann::json system_message;
    system_message["role"] = "system";
    system_message["content"] = "Name folders. Return only valid JSON.";
    request["messages"].push_back(system_message);

    nlohmann::json user_message;
    user_message["role"] = "user";
    user_message["content"] = prompt;
    request["messages"].push_back(user_message);

    // Send the HTTP request.
    httplib::Client client("127.0.0.1", 8080);

    httplib::Result response = client.Post(
        "/v1/chat/completions",
        request.dump(),
        "application/json"
    );

    if (!response)
    {
        if (print_results)
        {
            std::cout << "Could not connect to the LLM server.\n";
        }

        return results;
    }

    if (response->status != 200)
    {
        if (print_results)
        {
            std::cout << "HTTP error: " << response->status << "\n";
        }

        return results;
    }

    // Read the server's JSON response.
    nlohmann::json server_response =
        nlohmann::json::parse(response->body);

    std::string content =
        server_response["choices"][0]["message"]["content"];

    // The model's answer is also JSON, stored inside a string.
    nlohmann::json answer = nlohmann::json::parse(content);

    for (size_t i = 0; i < answer["clusters"].size(); i++)
    {
        named_cluster result;

        result.cluster_id = answer["clusters"][i]["cluster_id"];
        result.folder_name = answer["clusters"][i]["folder_name"];

        results.push_back(result);
    }

    // Print each cluster and its assigned folder name.
    if (print_results)
    {
        for (size_t i = 0; i < results.size(); i++)
        {
            std::cout << "\nCluster " << results[i].cluster_id
                      << ": " << results[i].folder_name << "\n";

            for (size_t j = 0;
                 j < clusters[results[i].cluster_id].size(); j++)
            {
                std::cout << "  - "
                          << clusters[results[i].cluster_id][j]
                          << "\n";
            }
        }

        std::cout << "\n";
    }

    return results;
}
