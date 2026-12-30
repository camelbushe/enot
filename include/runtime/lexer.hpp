#pragma once

#include <stddef.h>
#include <string_view>
#include <vector>
#include <optional>
#include <unordered_map>
#include <utility>

#include "source_manager.hpp"
#include "diagnostic_manager.hpp"

class DiagnosticManager;

enum class TokenType {
	LITERAL_NUMBER,
	LITERAL_STRING,
	LITERAL_BOOLEAN,

	OPERATOR_PLUS,
	OPERATOR_MINUS,
	OPERATOR_MULTIPLY,
	OPERATOR_DIVIDE,
	OPERATOR_POWER,
	OPERATOR_ASSIGMENT,

	OPERATOR_TYPE_CAST,
	OPERATOR_HARD_TYPE_CAST,

	OPERATOR_AND,
	OPERATOR_OR,
	OPERATOR_NOT,
	OPERATOR_IS,
	OPERATOR_IMPLICATION,
	
	OPERATOR_NOT_EQUAL,
	OPERATOR_GREATER,
	OPERATOR_LESS,
	OPERATOR_GREATER_OR_EQUAL,
	OPERATOR_LESS_OR_EQUAL,

	LEFT_PAREN,
	RIGHT_PAREN,
	LEFT_BRACE,
	RIGHT_BRACE,
	COLON,
	SEMICOLON,

	KEYWORD_VARIABLE,
	KEYWORD_CONSTANT,
	KEYWORD_NAMED,
	KEYWORD_IF,
	KEYWORD_ELSE,
	KEYWORD_WHILE,
	KEYWORD_FOR,
	KEYWORD_REPEAT,
	KEYWORD_BREAK,
	KEYWORD_CONTINUE,
	KEYWORD_ECHO,
	
	IDENTIFIER,

	UNKNOWN,
	END_OF_FILE,
};


struct RservedWord {
	std::string_view word;
	TokenType token_type;
};


struct Token {
	TokenType type;
	std::string_view value;
	Span span;
};

class Lexer {
private:
	DiagnosticManager& diagnostic_manager;
	std::vector<Token> tokens;
	const Source& source;
	std::string_view code;
	size_t position = 0;

	std::unordered_map<std::string_view, TokenType> reserved_words = {
		{"constant", TokenType::KEYWORD_CONSTANT},
		{"variable", TokenType::KEYWORD_VARIABLE},
		{"if", TokenType::KEYWORD_IF},
		{"named", TokenType::KEYWORD_NAMED},
		{"else", TokenType::KEYWORD_ELSE},
		{"while", TokenType::KEYWORD_WHILE},
		{"for", TokenType::KEYWORD_FOR},
		{"repeat", TokenType::KEYWORD_REPEAT},
		{"break", TokenType::KEYWORD_BREAK},
		{"continue", TokenType::KEYWORD_CONTINUE},
		{"echo", TokenType::KEYWORD_ECHO},

		{"and", TokenType::OPERATOR_AND},
		{"or", TokenType::OPERATOR_OR},
		{"not", TokenType::OPERATOR_NOT},
		{"is", TokenType::OPERATOR_IS},
		{"to", TokenType::OPERATOR_TYPE_CAST},
		{"trust", TokenType::OPERATOR_HARD_TYPE_CAST},

		{"true", TokenType::LITERAL_BOOLEAN},
		{"false", TokenType::LITERAL_BOOLEAN}
	};

	std::vector<std::pair<std::string_view, TokenType>> matches = {
		{"+", TokenType::OPERATOR_PLUS},
		{"->", TokenType::OPERATOR_IMPLICATION},
		{"-", TokenType::OPERATOR_MINUS},
		{"*", TokenType::OPERATOR_MULTIPLY},
		{"/", TokenType::OPERATOR_DIVIDE},
		{"^", TokenType::OPERATOR_POWER},
		{"(", TokenType::LEFT_PAREN},
		{")", TokenType::RIGHT_PAREN},
		{"{", TokenType::LEFT_BRACE},
		{"}", TokenType::RIGHT_BRACE},
		{";", TokenType::SEMICOLON},
		{":=", TokenType::OPERATOR_ASSIGMENT},	
		{":", TokenType::COLON},
		{"!=", TokenType::OPERATOR_NOT_EQUAL},
		{">=", TokenType::OPERATOR_GREATER_OR_EQUAL},
		{">", TokenType::OPERATOR_GREATER},
		{"<=", TokenType::OPERATOR_LESS_OR_EQUAL},
		{"<", TokenType::OPERATOR_LESS},
	};
	
	TokenType get_word_token(std::string_view word);
	Span create_span(size_t start, size_t end);
	bool is_valid_word_symbol(char symbol);
	bool is_ignored_symbol();
	bool is_in_text(int distance = 0);

	char peek(int step = 0);
	void advice(unsigned int step = 1);
	
	bool is(char symbol);
	bool is(char symbol, int distance);
	bool is(std::string_view string);

	void add_token(TokenType token_type, size_t length);
	bool match();


public:
	std::optional<std::string_view> get_stringified_token(
		TokenType token_type
	);
	std::vector<Token> tokenize();

	Lexer(const Source& source, DiagnosticManager& diagnostic_manager);
};