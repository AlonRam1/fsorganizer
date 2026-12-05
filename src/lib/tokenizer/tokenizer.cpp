#include "tokenizer.hpp"

#include <stdexcept>
#include <string>
#include <vector>

// Add semantic file type context to a filename before tokenization.
std::string add_file_type_context(const std::string& filename)
{
    size_t dot_position = filename.find_last_of('.');

    // If there is no extension, return the original filename.
    if (dot_position == std::string::npos || dot_position == 0)
    {
        return filename;
    }

    std::string file_type = filename.substr(dot_position + 1);

    std::string context;

    // Programming / source code
    if (file_type == "cpp" ||
        file_type == "hpp" ||
        file_type == "c" ||
        file_type == "h" ||
        file_type == "py" ||
        file_type == "js" ||
        file_type == "java" ||
        file_type == "rs" ||
        file_type == "go" ||
        file_type == "sh")
    {
        context = "source code software development";
    }

    // Documents
    else if (file_type == "pdf" ||
             file_type == "doc" ||
             file_type == "docx" ||
             file_type == "odt" ||
             file_type == "rtf" ||
             file_type == "txt" ||
             file_type == "md")
    {
        context = "written data text";
    }

    // Spreadsheets
    else if (file_type == "xls" ||
             file_type == "xlsx" ||
             file_type == "ods" ||
             file_type == "csv")
    {
        context = "table statistics";
    }

    // Images
    else if (file_type == "jpg" ||
             file_type == "jpeg" ||
             file_type == "png" ||
             file_type == "gif" ||
             file_type == "heic" ||
             file_type == "tiff" ||
             file_type == "webp")
    {
        context = "static image";
    }

    // Audio
    else if (file_type == "mp3" ||
             file_type == "wav" ||
             file_type == "flac" ||
             file_type == "m4a" ||
             file_type == "ogg")
    {
        context = "audio track";
    }

    // Video
    else if (file_type == "mp4" ||
             file_type == "mkv" ||
             file_type == "mov" ||
             file_type == "webm" ||
             file_type == "avi")
    {
        context = "movie";
    }

    // Archives
    else if (file_type == "zip" ||
             file_type == "tar" ||
             file_type == "gz" ||
             file_type == "7z" ||
             file_type == "rar")
    {
        context = "compressed data";
    }

    // Backups
    else if (file_type == "bak" ||
             file_type == "ab" ||
             file_type == "img")
    {
        context = "backup archive";
    }

    // If the extension isn't in our rule system, leave the filename alone.
    if (context.empty())
    {
        return filename;
    }

    return filename + " " + context;
}


std::vector<llama_token> tokenize_string(
    const llama_vocab* vocab,
    const std::string& text
){
    std::vector<llama_token> tokens(text.size());

    // Tokenize string.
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
){
    std::vector<std::vector<llama_token>> tokens;

    // Add semantic file type context before tokenizing each filename.
    for (size_t i = 0; i < text.size(); i++)
    {
        std::string filename_with_context =
            add_file_type_context(text[i]);

        tokens.push_back(
            tokenize_string(vocab, filename_with_context)
        );
    }

    return tokens;
}


llama_batch create_llama_batch(
    const std::vector<std::vector<llama_token>>& token_sequences
) {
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
    for (size_t sequence_index = 0;
         sequence_index < token_sequences.size();
         sequence_index++)
    {
        const std::vector<llama_token>& sequence =
            token_sequences[sequence_index];

        for (size_t position = 0; position < sequence.size(); position++)
        {
            batch.token[token_index] = sequence[position];
            batch.pos[token_index] = static_cast<llama_pos>(position);

            batch.n_seq_id[token_index] = 1;
            batch.seq_id[token_index][0] =
                static_cast<llama_seq_id>(sequence_index);

            batch.logits[token_index] = 1;

            token_index++;
        }
    }

    batch.n_tokens = total_tokens;

    return batch;
}
