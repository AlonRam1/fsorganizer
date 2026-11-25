#include "tokenizer.hpp"

#include <stdexcept>

std::vector<llama_token> tokenize_string(
    const llama_vocab* vocab,
    const std::string& text	
){
    std::vector<llama_token> tokens(text.size()); //initialize buffer for returned tokens. make it as big as the given filename.
	
    //tokenize string
    int token_count = llama_tokenize(
        vocab,
        text.c_str(), //C-style string, required for llama API
        text.size(),
        tokens.data(), 
        tokens.size(),
        true, //add_special flag
        false //parse_special flag
    );

    //if tokenize returns error, try to see if it's because tokens (buffer) is full. 
    if (token_count < 0) 
    {
        tokens.resize(-token_count); //if tokenize fails because of buffer to full, it returns space_missing * (-1)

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
        throw std::runtime_error("Tokenization failed"); //throw exception
    }

    tokens.resize(token_count); //resize the returned buffer to be the exact size of the given token, incase it's initial size (which is text->size) has more spaces than the token.
    return tokens;
}

std::vector<std::vector<llama_token>> tokenize_batch(
	const llama_vocab* vocab, 
	const std::vector<std::string>& text
){
	std::vector<std::vector<llama_token>> tokens;

	//iterate and tokenize each individual string in the text vector, while inserting the tokens into the tokens vector.
	for(int i = 0; i < text.size() ; i++)
	{
			tokens.push_back(tokenize_string(vocab, text[i]));
	}
	return tokens;
}


llama_batch create_llama_batch(
    const std::vector<std::vector<llama_token>>& token_sequences
) {
    int32_t total_tokens = 0;

	if (token_sequences.empty())
	{
    throw std::invalid_argument("Cannot create a batch with no sequences");
	}

	//loop through the given token vector and add up the size of all sequences (filenames)
    for (const std::vector<llama_token>& sequence : token_sequences)
	{
        total_tokens += static_cast<int32_t>(sequence.size());
    }

	//create llama batch object with the measured size of the total tokens
	//in constructor:
	//embd = 0 since we are passing token IDs and not floating point embedding vectors
	//n_seq_max = 1 since each token ID belongs to exactly 1 sequence ID
    llama_batch batch = llama_batch_init(total_tokens, 0, 1); 

	//handle constructor error (token ID vector has failed to initialize) 
    if (total_tokens > 0 && batch.token == nullptr)
	{
        throw std::runtime_error("Failed to allocate llama batch");
    }

	//copy tokens into created llama batch
    int32_t token_index = 0;

	//outer loop loops through all sequences in the given sequence vector
	//inner loop loops through each sequence and copies the tokens inside it into the batch (alongside required metadata)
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

            batch.logits[token_index] = 1; //batch.logits[index] controls whether the token at index is an output token

            token_index++;
        }
    }

    batch.n_tokens = total_tokens;

    return batch;
}
