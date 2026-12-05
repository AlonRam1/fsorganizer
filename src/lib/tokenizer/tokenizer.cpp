#include "tokenizer.hpp"
#include "dataset.hpp"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <string>
#include <vector>

// Add semantic file type context to a filename using the extension config.
std::string add_file_type_context(
    const std::string& filename,
    const ExtensionConfig& config
)
{
    const std::size_t dot_position = filename.find_last_of('.');

    // If there is no extension, return the original filename.
    if (dot_position == std::string::npos || dot_position == 0)
    {
        return filename;
    }

    // Extract the extension, including the dot.
    std::string file_extension = filename.substr(dot_position);

    // Make the extension lowercase for case-insensitive matching.
    std::transform(
        file_extension.begin(),
        file_extension.end(),
        file_extension.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(std::tolower(c));
        }
    );

    // Find the matching description in the config.
    for (std::size_t i = 0; i < config.descriptions.size(); ++i)
    {
        for (const std::string& extension : config.extensions[i])
        {
            if (file_extension == extension)
            {
                return filename + " " + config.descriptions[i];
            }
        }
    }

    // Unknown extension: leave the filename unchanged.
    return filename;
}


std::vector<llama_token> tokenize_string(
    const llama_vocab* vocab,
    const std::string& text
)
{
    std::vector<llama_token> tokens(text.size());

    int token_count = llama_tokenize(
        vocab,
        text.c_str(),
        text.size(),
        tokens.data(),
        tokens.size(),
        true,
        false
    );

    // If the token buffer is too small, resize it and try again.
    if (token_count < 0)
    {
        tokens.resize(-token_count);

        token_count = llama_tokenize(
            vocab,
            text.c_str(),
            text.size(),
            tokens.data(),
            tokens.size(),
            true,
            false
        );
    }

    if (token_count < 0)
    {
        throw std::runtime_error("Tokenization failed");
    }

    tokens.resize(token_count);

    return tokens;
}


std::vector<std::vector<llama_token>> tokenize_batch(
    const llama_vocab* vocab,
    const std::vector<std::string>& text
)
{
    const ExtensionConfig config =
        load_extension_config("data/extension_descriptions.conf");

    std::vector<std::vector<llama_token>> tokens;
    tokens.reserve(text.size());

    for (const std::string& filename : text)
    {
        const std::string filename_with_context =
            add_file_type_context(filename, config);

        tokens.push_back(
            tokenize_string(vocab, filename_with_context)
        );
    }

    return tokens;
}

llama_batch create_llama_batch(
    const std::vector<std::vector<llama_token>>& token_sequences
)
{
    int32_t total_tokens = 0;

    if (token_sequences.empty())
    {
        throw std::invalid_argument(
            "Cannot create a batch with no sequences"
        );
    }

    // Calculate the total number of tokens across all sequences.
    for (const std::vector<llama_token>& sequence : token_sequences)
    {
        total_tokens += static_cast<int32_t>(sequence.size());
    }

    // Create a batch for token IDs.
    llama_batch batch = llama_batch_init(total_tokens, 0, 1);

    if (total_tokens > 0 && batch.token == nullptr)
    {
        throw std::runtime_error("Failed to allocate llama batch");
    }

    int32_t token_index = 0;

    // Copy tokens and their metadata into the batch.
    for (std::size_t sequence_index = 0;
         sequence_index < token_sequences.size();
         ++sequence_index)
    {
        const std::vector<llama_token>& sequence =
            token_sequences[sequence_index];

        for (std::size_t position = 0;
             position < sequence.size();
             ++position)
        {
            batch.token[token_index] = sequence[position];
            batch.pos[token_index] = static_cast<llama_pos>(position);

            batch.n_seq_id[token_index] = 1;
            batch.seq_id[token_index][0] =
                static_cast<llama_seq_id>(sequence_index);

            batch.logits[token_index] = 1;

            ++token_index;
        }
    }

    batch.n_tokens = total_tokens;

    return batch;
}
