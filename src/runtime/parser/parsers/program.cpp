#include <memory>
#include <utility>
#include <vector>

#include "runtime/parser.hpp"
#include "runtime/nodes/node.hpp"
#include "runtime/nodes/program.hpp"
#include "runtime/nodes/expression.hpp"
#include "runtime/nodes/statement.hpp"
#include "runtime/lexer.hpp"

std::unique_ptr<Node> Parser::completed_construction() {
	switch (peek().type) {
	case TokenType::KEYWORD_VARIABLE:
		return parse_with_span(&Parser::variable_declaration);
	case TokenType::KEYWORD_CONSTANT:
		return parse_with_span(&Parser::constant_declaration);
	case TokenType::KEYWORD_BREAK:
		return parse_with_span(&Parser::break_jump);
	case TokenType::KEYWORD_ECHO:
		return parse_with_span(&Parser::echo);
	case TokenType::KEYWORD_CONTINUE:
		return parse_with_span(&Parser::continue_jump);
	case TokenType::IDENTIFIER:
		if (peek(1).type == TokenType::COLON) {
			return parse_with_span(&Parser::constant_declaration);
		}
		if (peek(1).type == TokenType::OPERATOR_ASSIGMENT) {
			return parse_with_span(&Parser::identifier_assigment);
		}
		break;
	}

	return expression();
}	

std::unique_ptr<Node> Parser::construction() {
	TokenType current_token_type = peek().type;

	switch (current_token_type) {
	case TokenType::LEFT_BRACE:
		return parse_with_span(&Parser::block);
	case TokenType::KEYWORD_IF:
		return parse_with_span(&Parser::if_condition);
	case TokenType::KEYWORD_NAMED:
		return parse_with_span(&Parser::named_loop);
	case TokenType::KEYWORD_WHILE:
		return parse_with_span(&Parser::while_loop);
	case TokenType::KEYWORD_FOR:
		return parse_with_span(&Parser::for_loop);
	case TokenType::KEYWORD_REPEAT:
		return parse_with_span(&Parser::repeat_loop);
	}

	std::unique_ptr<Node> node = completed_construction();
	except(TokenType::SEMICOLON, "A semicolon was expected");

	return node;	
}

std::unique_ptr<Node> Parser::parse() {
	std::vector<std::unique_ptr<Node>> nodes;

	while (!is_end_of_source()) {
		nodes.push_back(construction());
	}

	return std::make_unique<ProgramNode>(std::move(nodes));
}