#include <vector>
#include <memory>
#include <utility>

#include "runtime/parser.hpp"
#include "runtime/nodes/statement.hpp"
#include "runtime/nodes/type.hpp"
#include "diagnostic_manager.hpp"
#include "runtime/lexer.hpp"
#include "runtime/nodes/node.hpp"
#include "source_manager.hpp"

struct ExpressionNode;

std::unique_ptr<ConstantDeclarationNode> Parser::constant_declaration() {
	if (peek().type == TokenType::KEYWORD_CONSTANT) {
		advice();
	}

	const Token& identifier_token = consume(
		TokenType::IDENTIFIER, 
		"Constant name expected"
	);

	except(TokenType::COLON, "A colon was expected");
	std::unique_ptr<TypeNode> type = parse_with_span(&Parser::primitive_type);

	except(TokenType::OPERATOR_ASSIGMENT, "An assigment was expected");
	std::unique_ptr<ExpressionNode> value = expression();

	return std::make_unique<ConstantDeclarationNode>(
		&identifier_token, 
		std::move(type), 
		std::move(value)
	);
}

std::unique_ptr<VariableDeclarationNode> Parser::variable_declaration() {
	advice();
	
	const Token& identifier_token = consume(
		TokenType::IDENTIFIER, 
		"Variable name expected"
	);

	except(TokenType::COLON, "A colon was expected");
	std::unique_ptr<TypeNode> type = parse_with_span(&Parser::primitive_type);

	except(TokenType::OPERATOR_ASSIGMENT, "An assigment was expected");
	std::unique_ptr<ExpressionNode> value = expression();

	return std::make_unique<VariableDeclarationNode>(
		&identifier_token, 
		std::move(type), 
		std::move(value)
	);
}

std::unique_ptr<IdentifierAssigmentNode> Parser::identifier_assigment() {
	const Token& identifier_token = peek();

	advice(2);

	std::unique_ptr<ExpressionNode> value = expression();

	return std::make_unique<IdentifierAssigmentNode>(
		&identifier_token,
		std::move(value)
	);
}

std::unique_ptr<BlockNode> Parser::block() {
	Token start_token = peek();
	advice();

	std::vector<std::unique_ptr<Node>> nodes;

	while (!is_end_of_source() && !isTokenType(TokenType::RIGHT_BRACE)) {
		nodes.push_back(construction());
	}

	except(TokenType::RIGHT_BRACE, "Unclosed brace", start_token);
	
	return std::make_unique<BlockNode>(std::move(nodes));
}

std::unique_ptr<IfConditionNode> Parser::if_condition() {
	advice();

	except(TokenType::LEFT_PAREN, "A left paren was expected");
	std::unique_ptr<ExpressionNode> condition = expression();
	except(TokenType::RIGHT_PAREN, "A right paren was expected");

	std::unique_ptr<Node> body = construction();

	std::unique_ptr<IfConditionNode> node = std::make_unique<IfConditionNode>(
		std::move(condition), 
		std::move(body)
	);

	if (match({TokenType::KEYWORD_ELSE})) {
		node->else_body = std::move(construction());
	}

	return node;
}

std::unique_ptr<WhileLoopNode> Parser::while_loop() {
	advice();

	except(TokenType::LEFT_PAREN, "A left paren was expected");
	std::unique_ptr<ExpressionNode> condition = expression();
	except(TokenType::RIGHT_PAREN, "A right paren was expected");

	std::unique_ptr<Node> body = construction();

	std::unique_ptr<Node> else_body;
	if (match({TokenType::KEYWORD_ELSE})) {
		else_body = construction();
	}

	return std::make_unique<WhileLoopNode>(
		std::move(condition), 
		std::move(body),
		std::move(else_body)
	);
}

std::unique_ptr<ForLoopNode> Parser::for_loop() {
	advice();

	except(TokenType::LEFT_PAREN, "A left paren was expected");

	require({TokenType::KEYWORD_VARIABLE}, "A variable declaration expected");
	std::unique_ptr<VariableDeclarationNode> initializer = parse_with_span(
		&Parser::variable_declaration
	);
	except(TokenType::SEMICOLON, "A semicilon was expected");

	std::unique_ptr<ExpressionNode> condition = expression();
	except(TokenType::SEMICOLON, "A semicilon was expected");

	require(
		{TokenType::IDENTIFIER, TokenType::OPERATOR_ASSIGMENT}, 
		"An identifier assigment was expected"
	);
	std::unique_ptr<IdentifierAssigmentNode> step = parse_with_span(
		&Parser::identifier_assigment
	);
	
	except(TokenType::RIGHT_PAREN, "A right paren was expected");

	std::unique_ptr<Node> body = construction();

	std::unique_ptr<ForLoopNode> node = std::make_unique<ForLoopNode>(
		std::move(initializer),
		std::move(condition),
		std::move(step),
		std::move(body)
	);

	if (match({TokenType::KEYWORD_ELSE})) {
		node->else_body = construction();
	}
	
	return node;
}

std::unique_ptr<RepeatLoopNode> Parser::repeat_loop() {
	advice();

	except(TokenType::LEFT_PAREN, "A left paren was expected");
	std::unique_ptr<ExpressionNode> iterations = expression();
	except(TokenType::RIGHT_PAREN, "A right paren was expected");

	std::unique_ptr<Node> body = construction();

	std::unique_ptr<RepeatLoopNode> node = std::make_unique<RepeatLoopNode>(
		std::move(iterations), 
		std::move(body)
	);

	if (match({TokenType::KEYWORD_ELSE})) {
		node->else_body = construction();
	}

	return node;
}

std::unique_ptr<LoopNode> Parser::named_loop() {
	advice();
	
	const Token& identifier_token = consume(
		TokenType::IDENTIFIER, 
		"Identifier name expected"
	);

	std::unique_ptr<LoopNode> loop;

	switch (peek().type) {
	case TokenType::KEYWORD_WHILE:
		loop = parse_with_span(&Parser::while_loop);
		break;
	case TokenType::KEYWORD_FOR:
		loop = parse_with_span(&Parser::for_loop);
		break;
	case TokenType::KEYWORD_REPEAT:
		loop = parse_with_span(&Parser::repeat_loop);
		break;
	default:
		diagnostic_manager.error(peek().span, "Unknown loop");
	}

	loop->identifier_token = &identifier_token;
	return std::move(loop);
}

std::unique_ptr<BreakJumpNode> Parser::break_jump() {
	advice();

	std::unique_ptr<BreakJumpNode> node = std::make_unique<BreakJumpNode>();
	
	if (match({TokenType::IDENTIFIER})) {
		node->loop_identifier_token = &peek(-1);
	}

	return node;
}

std::unique_ptr<ContinueJumpNode> Parser::continue_jump() {
	advice();

	std::unique_ptr<ContinueJumpNode> node = 
		std::make_unique<ContinueJumpNode>();
	
	if (match({TokenType::IDENTIFIER})) {
		node->loop_identifier_token = &peek(-1);
	}

	return node;
}

std::unique_ptr<EchoNode> Parser::echo() {
	advice();

	return std::make_unique<EchoNode>(
		expression()
	);
}