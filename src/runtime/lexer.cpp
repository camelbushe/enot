#include "runtime/lexer.hpp"

#include <string_view>
#include <unordered_map>
#include <cctype>
#include <string>

#include "diagnostic_manager.hpp"


TokenType Lexer::get_word_token(std::string_view word) {
    if (auto it = reserved_words.find(word); it != reserved_words.end()) {
        return it->second;
    }
    return TokenType::IDENTIFIER;
}

Span Lexer::create_span(size_t start, size_t end) {
	return Span(start, end, source.file_id);
}

bool Lexer::is_valid_word_symbol(char symbol) {
	return std::isalpha(symbol) || (symbol == '_');
}

bool Lexer::is_ignored_symbol() {
	return (
		code[position] == ' ' ||
		code[position] == '\n' 
	);
}

bool Lexer::is_in_text(int distance) {
	int location = position + distance;

	if (location < 0) return false;

	return location < code.length();
}

bool Lexer::is(char symbol) {
	return peek() == symbol;
}

bool Lexer::is(char symbol, int distance) {
	return peek(distance) == symbol;
}

bool Lexer::is(std::string_view string) {
	for (int i = 0; i < string.size(); i++) {
		if (string[i] != peek(i)) {
			return false;
		}
	}

	return true;
}

char Lexer::peek(int step) {
	return code[position + step];
}

void Lexer::advice(unsigned int step) {
	position += step;
}

void Lexer::add_token(TokenType token_type, size_t length) {
	tokens.push_back({
		token_type,
		code.substr(position, length),
		create_span(position, position + length)
	});

	advice(length);
}

bool Lexer::match() {
	for (const auto& [token, type] : matches) {
		if (is(token)) {
			add_token(type, token.length());
			return true;
		}
	}

	return false;
}

std::optional<std::string_view> Lexer::get_stringified_token(
	TokenType token_type
) {
	for (const auto& [string, type] : matches) {
		if (type == token_type) {
			return string;
		}
	}

	for (const auto& [string, type] : reserved_words) {
		if (type == token_type) {
			return string;
		}
	}

	return std::nullopt;
}

std::vector<Token> Lexer::tokenize() {
	while(is_in_text()) {
		if (is_ignored_symbol()) {
			while (is_ignored_symbol() && is_in_text()) {
				advice();
			}
			continue;
		}

		if (is("//")) {
			while (!is('\n') && is_in_text()) {
				advice();
			}
			continue;
		}

		if (std::isdigit(peek())) {
			size_t length = 1;
			bool has_dot = false;

			while (std::isdigit(peek(length)) || (is('.', length) && !has_dot)) {
				if (is('.', length)) {
					has_dot = true;
				}
				length++;
			}

			add_token(TokenType::LITERAL_NUMBER, length);
			continue;
		}

		if (is('"')) {
			size_t start = position;

			advice();

			while (!is('"') && is_in_text()) {
				advice();
			}

			if (!is_in_text()) {
				diagnostic_manager.error(
					{start, start + 1},
					"Unclosed quotation mark"
				);
			}

			advice();

			tokens.push_back({
				TokenType::LITERAL_STRING,
				code.substr(start + 1, position - start - 2),
				create_span(start, position)
			});
			
			continue;
		}

		if (is_valid_word_symbol(peek())) {
			size_t length = 1;
			while (
				is_in_text(length) && 
				is_valid_word_symbol(peek(length)) || std::isdigit(peek(length))
			) {
				length++;
			}

			add_token(
				get_word_token(source.code.substr(position, length)),
				length
			);
			
			continue;
		}

		if (match()) {
			continue;
		}

		add_token(TokenType::UNKNOWN, 1);
	}

	tokens.push_back({
		TokenType::END_OF_FILE,
		"EOF",
		create_span(position, position + 1)
	});

	return tokens;
};

Lexer::Lexer(const Source& source, DiagnosticManager& diagnostic_manager) : 
	source(source), 
	diagnostic_manager(diagnostic_manager),
	code(source.code) {}