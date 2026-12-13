#include <utility>

#include "runtime/nodes/statement.hpp"
#include "runtime/visitor.hpp"

struct Node;
struct Token;

void ConstantDeclarationNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

ConstantDeclarationNode::ConstantDeclarationNode(
	const Token* identifier_token,
	std::unique_ptr<TypeNode> type,
	std::unique_ptr<ExpressionNode> value
) :
	identifier_token(identifier_token),
	type(std::move(type)),
	value(std::move(value)) {}

void VariableDeclarationNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

VariableDeclarationNode::VariableDeclarationNode(
	const Token* identifier_token,
	std::unique_ptr<TypeNode> type,
	std::unique_ptr<ExpressionNode> value
) :
	identifier_token(identifier_token),
	type(std::move(type)),
	value(std::move(value)) {}

void IdentifierAssigmentNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

IdentifierAssigmentNode::IdentifierAssigmentNode(
	const Token* identifier_token,
	std::unique_ptr<ExpressionNode> value
) : 
	identifier_token(identifier_token),
	value(std::move(value))
{}

void BlockNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

BlockNode::BlockNode(std::vector<std::unique_ptr<Node>> constructions) :
	constructions(std::move(constructions)) {}

void IfConditionNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

IfConditionNode::IfConditionNode(
	std::unique_ptr<ExpressionNode> condition,
	std::unique_ptr<Node> body
) :
	condition(std::move(condition)),
	body(std::move(body)) {}

void WhileLoopNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

WhileLoopNode::WhileLoopNode(
	std::unique_ptr<ExpressionNode> condition,
	std::unique_ptr<Node> body,
	std::unique_ptr<Node> else_body
) :
	condition(std::move(condition)),
	body(std::move(body)),
	else_body(std::move(else_body)) {}

void ForLoopNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

ForLoopNode::ForLoopNode(
	std::unique_ptr<VariableDeclarationNode> initializer,
	std::unique_ptr<ExpressionNode> condition,
	std::unique_ptr<IdentifierAssigmentNode> step,
	std::unique_ptr<Node> body
) :
	initializer(std::move(initializer)),
	condition(std::move(condition)),
	step(std::move(step)),
	body(std::move(body)) {}

void RepeatLoopNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

RepeatLoopNode::RepeatLoopNode(
	std::unique_ptr<ExpressionNode> iterations,
	std::unique_ptr<Node> body
) :
	iterations(std::move(iterations)),
	body(std::move(body)) {}

void BreakJumpNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

void ContinueJumpNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

void EchoNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

EchoNode::EchoNode(std::unique_ptr<ExpressionNode> text) : 
	text(std::move(text)) {}