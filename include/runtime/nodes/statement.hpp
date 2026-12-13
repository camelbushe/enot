#pragma once

#include <memory>
#include <vector>
#include <optional>

#include "node.hpp"
#include "runtime/nodes/expression.hpp"
#include "runtime/nodes/type.hpp"

struct TypeNode;
struct ExpressionNode;
struct Token;

struct StatementNode : Node {};

struct ConstantDeclarationNode : StatementNode {
	const Token* identifier_token;
	std::unique_ptr<TypeNode> type;
	std::unique_ptr<ExpressionNode> value;

	void accept(Visitor* visitor) override;

	ConstantDeclarationNode(
		const Token* identifier_token, 
		std::unique_ptr<TypeNode> type, 
		std::unique_ptr<ExpressionNode> value
	);
};

struct VariableDeclarationNode : StatementNode {
	const Token* identifier_token;
	std::unique_ptr<TypeNode> type;
	std::unique_ptr<ExpressionNode> value;

	void accept(Visitor* visitor) override;

	VariableDeclarationNode(
		const Token* identifier_token, 
		std::unique_ptr<TypeNode> type, 
		std::unique_ptr<ExpressionNode> value
	);
};

struct IdentifierAssigmentNode : StatementNode {
	const Token* identifier_token;
	std::unique_ptr<ExpressionNode> value;

	void accept(Visitor* visitor) override;

	IdentifierAssigmentNode(
		const Token* identifier_token, 
		std::unique_ptr<ExpressionNode> value
	);
};

struct BlockNode : StatementNode {
	std::vector<std::unique_ptr<Node>> constructions;

	void accept(Visitor* visitor) override;

	BlockNode(std::vector<std::unique_ptr<Node>> nodes);
};

struct IfConditionNode : StatementNode {
	std::unique_ptr<ExpressionNode> condition;
	std::unique_ptr<Node> body;
	std::unique_ptr<Node> else_body = nullptr;

	void accept(Visitor* visitor) override;

	IfConditionNode(
		std::unique_ptr<ExpressionNode> condition,
		std::unique_ptr<Node> body
	);
};

struct LoopNode : StatementNode {
	const Token* identifier_token = nullptr;
};

struct WhileLoopNode : LoopNode {
	std::unique_ptr<ExpressionNode> condition;
	std::unique_ptr<Node> body;
	std::unique_ptr<Node> else_body = nullptr;

	void accept(Visitor* visitor) override;

	WhileLoopNode(
		std::unique_ptr<ExpressionNode> condition,
		std::unique_ptr<Node> body,
		std::unique_ptr<Node> else_body
	);
};

struct ForLoopNode : LoopNode {
	std::unique_ptr<VariableDeclarationNode> initializer;
	std::unique_ptr<ExpressionNode> condition;
	std::unique_ptr<IdentifierAssigmentNode> step;
	std::unique_ptr<Node> body;
	std::unique_ptr<Node> else_body = nullptr;

	void accept(Visitor* visitor) override;

	ForLoopNode(
		std::unique_ptr<VariableDeclarationNode> initializer,
		std::unique_ptr<ExpressionNode> condition,
		std::unique_ptr<IdentifierAssigmentNode> step,
		std::unique_ptr<Node> body
	);
};

struct RepeatLoopNode : LoopNode {
	std::unique_ptr<ExpressionNode> iterations;
	std::unique_ptr<Node> body;
	std::unique_ptr<Node> else_body = nullptr;

	void accept(Visitor* visitor) override;

	RepeatLoopNode(
		std::unique_ptr<ExpressionNode> iterations,
		std::unique_ptr<Node> body
	);
};

struct BreakJumpNode : StatementNode {
	const Token* loop_identifier_token = nullptr;

	void accept(Visitor* visitor) override;
};

struct ContinueJumpNode : StatementNode {
	const Token* loop_identifier_token = nullptr;

	void accept(Visitor* visitor) override;
};

struct EchoNode : StatementNode {
	std::unique_ptr<ExpressionNode> text;

	void accept(Visitor* visitor) override;

	EchoNode(
		std::unique_ptr<ExpressionNode> text
	);
};