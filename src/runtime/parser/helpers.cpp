#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include "runtime/parser.hpp"
#include "diagnostic_manager.hpp"
#include "runtime/lexer.hpp"
#include "source_manager.hpp"


bool Parser::is_end_of_source() {
	return peek().type == TokenType::END_OF_FILE;
}

bool Parser::isTokenType(TokenType type) {
	if (is_end_of_source()) {
		return false;
	}
	return tokens[position].type == type;
}

bool Parser::match(std::vector<TokenType> types) {
	for (TokenType type : types) {
		if (isTokenType(type)) {
			advice();
			return true;
		}
	}
	return false;
}


void Parser::except(
	TokenType expected_token, 
	std::string_view error_message
) {
	except(expected_token, error_message, peek());
}

void Parser::except(
	TokenType expected_token,
	std::string_view error_message,
	Token highlighted_token
) {
	if (!match({expected_token})) {
		diagnostic_manager.error(
			highlighted_token.span,
			error_message
		);
	}
}

void Parser::require(
	std::vector<TokenType> expected_tokens, 
	std::string_view error_message
) {
	for (int i = 0; i < expected_tokens.size(); i++) {
		if (peek(i).type != expected_tokens[i]) {
			diagnostic_manager.error(
				peek().span, 
				error_message
			);
		}
	}
}

const Token& Parser::consume(
	TokenType expected_token, 
	std::string_view error_message,
	int highlight_token
) {
	if (match({expected_token})) {
		return tokens[position - 1];
	}

	diagnostic_manager.error(peek(highlight_token).span, error_message);
	throw std::runtime_error(std::string(error_message));
}

const Token& Parser::advice(int step) {
	position += step;
	return peek(-1);
}

const Token& Parser::peek(int step) {
	return tokens[position + step];
}