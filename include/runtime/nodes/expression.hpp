#pragma once

#include <memory>

#include "node.hpp"
#include "runtime/lexer.hpp"
#include "runtime/nodes/type.hpp"
#include "runtime/type_system/types.hpp"

struct Token;
struct Type;

enum class OperationKind {
    ADD,
    CONCATENATE,
    SUBSTRUCT,
    MULTIPLY,
    MULTIPLY_STRING,
    DIVIDE,
    RAISE_POWER,
	EQUAL,
	NOT_EQUAL,
	GREATER,
	LESS,
	GREATER_OR_EQUAL,
	LESS_OR_EQUAL,
	LOGICAL_AND,
	LOGICAL_OR,
	LOGICAL_NOT,
	IMPLICATION,
	NEGATION,
};

struct ExpressionNode : Node {
	std::shared_ptr<Type> type;
	OperationKind operation_kind;
};

struct BinaryExpressionNode : ExpressionNode {
	std::unique_ptr<ExpressionNode> left_operand;
	const Token* operator_token;
	std::unique_ptr<ExpressionNode> right_operand;

	void accept(Visitor* visitor) override;

	BinaryExpressionNode(
		std::unique_ptr<ExpressionNode> left_operand, 
		const Token* operator_token, 
		std::unique_ptr<ExpressionNode> right_operand
	);
};

struct PrefixExpressionNode : ExpressionNode {
	std::unique_ptr<ExpressionNode> operand;
	const Token* operator_token;

	void accept(Visitor* visitor) override;

	PrefixExpressionNode(
		const Token* operator_token,
		std::unique_ptr<ExpressionNode> operand
	);
};

struct IdentifierNode : ExpressionNode {
	const Token* identifier_token;

	void accept(Visitor* visitor) override;

	IdentifierNode(const Token* identifier_token);
};

struct LiteralNode : ExpressionNode {
	const Token* value_token;

	void accept(Visitor* visitor) override;

	LiteralNode(const Token* value_token);
};

struct TypeCastNode : ExpressionNode {
	std::unique_ptr<ExpressionNode> left_operand;
	const Token* operator_token;
	std::unique_ptr<TypeNode> right_operand;

	void accept(Visitor* visitor) override;

	TypeCastNode(
		std::unique_ptr<ExpressionNode> left_operand, 
		const Token* operator_token, 
		std::unique_ptr<TypeNode> right_operand
	);
};