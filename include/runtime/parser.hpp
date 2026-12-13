#pragma once

#include "diagnostic_manager.hpp"
#include "lexer.hpp"
#include "nodes/node.hpp"
#include "nodes/expression.hpp"
#include "nodes/statement.hpp"
#include "nodes/type.hpp"

#include <vector>
#include <memory>
#include <map>
#include <iostream>
#include <type_traits>

class Parser {
private:
	DiagnosticManager& diagnostic_manager;
	std::vector<Token> tokens;
	size_t position = 0;

	template <std::derived_from<Node> T, typename... Args>
	std::unique_ptr<T> parse_with_span(
		std::unique_ptr<T> (Parser::*method)(Args...)
	) {
		Span start_token_span = peek().span;
    	std::unique_ptr<T> node = (this->*method)();
		node->span = Span::merge(start_token_span, peek(-1).span);
    
    	return std::move(node);
	}

	bool is_end_of_source();
	bool isTokenType(TokenType type);
	bool match(std::vector<TokenType> types);
	
	void except(
		TokenType expected_token, 
		std::string_view error_message
	);
	void except(
		TokenType expected_token,
		std::string_view error_message,
		Token highlighted_token
	);
	
	void require(
		std::vector<TokenType> expected_tokens, 
		std::string_view error_message
	);

	const Token& consume(
		TokenType expected_token, 
		std::string_view error_message,
		int highlight_token = 0
	);
	const Token& advice(int step = 1);
	const Token& peek(int step = 0);
	
	std::unique_ptr<Node> completed_construction();
	std::unique_ptr<Node> construction();

	std::unique_ptr<ExpressionNode> expression();
	std::unique_ptr<ExpressionNode> term();
	std::unique_ptr<ExpressionNode> power();
	std::unique_ptr<ExpressionNode> primary();
	std::unique_ptr<ExpressionNode> comparison();
	std::unique_ptr<ExpressionNode> logics();
	std::unique_ptr<ExpressionNode> invertions();
	std::unique_ptr<ExpressionNode> type_cast();

	std::unique_ptr<PrimitiveTypeNode> primitive_type();

	std::unique_ptr<ConstantDeclarationNode> constant_declaration();
	std::unique_ptr<VariableDeclarationNode> variable_declaration();
	std::unique_ptr<IdentifierAssigmentNode> identifier_assigment();
	std::unique_ptr<BlockNode> block();
	std::unique_ptr<IfConditionNode> if_condition();
	std::unique_ptr<LoopNode> named_loop();
	std::unique_ptr<WhileLoopNode> while_loop();
	std::unique_ptr<ForLoopNode> for_loop();
	std::unique_ptr<RepeatLoopNode> repeat_loop();
	std::unique_ptr<BreakJumpNode> break_jump();
	std::unique_ptr<ContinueJumpNode> continue_jump();
	std::unique_ptr<EchoNode> echo();

public:
	std::unique_ptr<Node> parse();

	Parser(std::vector<Token> tokens, DiagnosticManager& diagnostic_manager);
};