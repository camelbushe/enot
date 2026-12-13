#include <utility>

#include "runtime/nodes/expression.hpp"
#include "runtime/visitor.hpp"

struct Token;

void BinaryExpressionNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

BinaryExpressionNode::BinaryExpressionNode(
	std::unique_ptr<ExpressionNode> left_operand, 
	const Token* operator_token, 
	std::unique_ptr<ExpressionNode> right_operand
) :
	left_operand(std::move(left_operand)),
	operator_token(operator_token),
	right_operand(std::move(right_operand)) {}

void PrefixExpressionNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

PrefixExpressionNode::PrefixExpressionNode(
	const Token* operator_token,
	std::unique_ptr<ExpressionNode> operand
) : 
	operator_token(operator_token),
	operand(std::move(operand)) {}

void IdentifierNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

IdentifierNode::IdentifierNode(const Token* identifier_token) : 
	identifier_token(identifier_token) {}

void LiteralNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

LiteralNode::LiteralNode(const Token* value_token) :
	value_token(value_token) {}

void TypeCastNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

TypeCastNode::TypeCastNode(
	std::unique_ptr<ExpressionNode> left_operand, 
	const Token* operator_token, 
	std::unique_ptr<TypeNode> right_operand
) :
	left_operand(std::move(left_operand)),
	operator_token(operator_token),
	right_operand(std::move(right_operand)) {}