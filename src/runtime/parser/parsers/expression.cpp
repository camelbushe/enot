#include <memory>
#include <utility>
#include <vector>

#include "runtime/parser.hpp"
#include "runtime/nodes/expression.hpp"
#include "runtime/nodes/type.hpp"
#include "diagnostic_manager.hpp"
#include "runtime/lexer.hpp"
#include "source_manager.hpp"

std::unique_ptr<ExpressionNode> Parser::expression() {
	std::unique_ptr<ExpressionNode> node = logics();

	while (match({TokenType::OPERATOR_PLUS, TokenType::OPERATOR_MINUS})) {
		const Token& operator_token = peek(-1);
		std::unique_ptr<ExpressionNode> right_operand = logics();

		Span span = Span::merge(node->span, right_operand->span);

		node = std::make_unique<BinaryExpressionNode>(
			std::move(node), 
			&operator_token, 
			std::move(right_operand)
		);

		node->span = span;
	}

	return node;
}

std::unique_ptr<ExpressionNode> Parser::logics() {
	std::unique_ptr<ExpressionNode> node = comparison();

	while (match({
		TokenType::OPERATOR_AND,
		TokenType::OPERATOR_OR,
	})) {
		const Token& operator_token = peek(-1);
		std::unique_ptr<ExpressionNode> right_operand = comparison();

		Span span = Span::merge(node->span, right_operand->span);

		node = std::make_unique<BinaryExpressionNode>(
			std::move(node), 
			&operator_token, 
			std::move(right_operand)
		);

		node->span = span;
	}

	return node;
}


std::unique_ptr<ExpressionNode> Parser::comparison() {
	std::unique_ptr<ExpressionNode> node = term();

	while (match({
		TokenType::OPERATOR_IS,
		TokenType::OPERATOR_NOT_EQUAL,
		TokenType::OPERATOR_GREATER, 
		TokenType::OPERATOR_LESS, 
		TokenType::OPERATOR_GREATER_OR_EQUAL, 
		TokenType::OPERATOR_LESS_OR_EQUAL,
		TokenType::OPERATOR_IMPLICATION
	})) {
		const Token& operator_token = peek(-1);
		std::unique_ptr<ExpressionNode> right_operand = comparison();

		Span span = Span::merge(node->span, right_operand->span);

		node = std::make_unique<BinaryExpressionNode>(
			std::move(node), 
			&operator_token, 
			std::move(right_operand)
		);

		node->span = span;
	}

	return node;
}

std::unique_ptr<ExpressionNode> Parser::term() {
	std::unique_ptr<ExpressionNode> node = power();

	while(match({TokenType::OPERATOR_MULTIPLY, TokenType::OPERATOR_DIVIDE})) {
		const Token& operator_token = peek(-1);
		std::unique_ptr<ExpressionNode> right_operand = power();

		Span span = Span::merge(node->span, right_operand->span);

		node = std::make_unique<BinaryExpressionNode>(
			std::move(node), 
			&operator_token, 
			std::move(right_operand)
		);

		node->span = span;
	}

	return node;
}


std::unique_ptr<ExpressionNode> Parser::power() {
	std::unique_ptr<ExpressionNode> node = invertions();

	if (match({TokenType::OPERATOR_POWER})) {
		const Token& operator_token = peek(-1);
		std::unique_ptr<ExpressionNode> right_operand = power();

		Span span = Span::merge(node->span, right_operand->span);

		node = std::make_unique<BinaryExpressionNode>(
			std::move(node), 
			&operator_token, 
			std::move(right_operand)
		);

		node->span = span;
	}

	return node;
}

std::unique_ptr<ExpressionNode> Parser::invertions() {
	if (match({TokenType::OPERATOR_NOT, TokenType::OPERATOR_MINUS})) {
		const Token& operator_token = peek(-1);
		std::unique_ptr<ExpressionNode> operand = invertions();
		
		Span span = Span::merge(operator_token.span, operand->span);

		std::unique_ptr<PrefixExpressionNode> node = 
			std::make_unique<PrefixExpressionNode>(
				&operator_token,
				std::move(operand)
			);

		node->span = span;

		return node;
	}

	return type_cast();
}

std::unique_ptr<ExpressionNode> Parser::type_cast() {
	std::unique_ptr<ExpressionNode> node = primary();
	
	if (match({
		TokenType::OPERATOR_TYPE_CAST, 
		TokenType::OPERATOR_HARD_TYPE_CAST
	})) {
		
		const Token& operator_token = peek(-1);
		std::unique_ptr<TypeNode> right_operand = parse_with_span(
			&Parser::primitive_type
		);

		Span span = Span::merge(node->span, right_operand->span);

		node = std::make_unique<TypeCastNode>(
			std::move(node),
			&operator_token,
			std::move(right_operand)
		);

		node->span = span;
	}
	
	return node;
}

std::unique_ptr<ExpressionNode> Parser::primary() {
	const Token& token = advice();
	
	switch (token.type) {
	case TokenType::LITERAL_NUMBER:
	case TokenType::LITERAL_STRING:
	case TokenType::LITERAL_BOOLEAN: {
			auto node = std::make_unique<LiteralNode>(&token);
			node->span = token.span;
			return node;
		}
	case TokenType::IDENTIFIER: {
			auto node = std::make_unique<IdentifierNode>(&token);
			node->span = token.span;
			return node;
		}
	case TokenType::LEFT_PAREN: {
		auto node = expression();
		except(TokenType::RIGHT_PAREN, "A right paren was expected");
		return node;
	}
	default:
		diagnostic_manager.error(token.span, "An expression was expected");
		return nullptr;
	}
	
}