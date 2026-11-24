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
