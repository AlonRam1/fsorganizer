#pragma once

#include <llama.h>
#include <string>
#include <vector>

std::vector<llama_token> tokenize_string(
    const llama_vocab* vocab,
    const std::string& text
);

std::vector<std::vector<llama_token>> tokenize_batch(
	const llama_vocab* vocab, 
	const std::vector<std::string>& text
);

llama_batch create_llama_batch(
    const std::vector<std::vector<llama_token>>& token_sequences
);

std::string add_file_type_context(const std::string& filename);
