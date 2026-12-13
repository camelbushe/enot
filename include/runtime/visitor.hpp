#pragma once

struct ProgramNode;

struct BinaryExpressionNode;
struct PrefixExpressionNode;
struct IdentifierNode;
struct LiteralNode;
struct TypeCastNode;

struct ConstantDeclarationNode;
struct VariableDeclarationNode;
struct IdentifierAssigmentNode;
struct BlockNode;
struct IfConditionNode;
struct WhileLoopNode;
struct ForLoopNode;
struct RepeatLoopNode;
struct JumpNode;
struct BreakJumpNode;
struct ContinueJumpNode;
struct EchoNode;

struct PrimitiveTypeNode;

class Visitor {
public:
	virtual void visit(ProgramNode* program_node);

	virtual void visit(BinaryExpressionNode* binary_expression_node);
	virtual void visit(PrefixExpressionNode* prefix_expression_node);
	virtual void visit(IdentifierNode* identifier_node);
	virtual void visit(LiteralNode* literal_node);
	virtual void visit(TypeCastNode* type_cast_node);

	virtual void visit(ConstantDeclarationNode* constant_declaration_node);
	virtual void visit(VariableDeclarationNode* variable_declaration_node);
	virtual void visit(IdentifierAssigmentNode* identifier_assigment_node);
	virtual void visit(BlockNode* block_node);
	virtual	void visit(IfConditionNode* if_condition_node);
	virtual void visit(WhileLoopNode* while_loop_node);
	virtual void visit(ForLoopNode* for_loop_node);
	virtual void visit(RepeatLoopNode* repeat_loop_node);
	virtual void visit(JumpNode* jump_node);
	virtual void visit(BreakJumpNode* break_jump_node);
	virtual void visit(ContinueJumpNode* continue_jump_node);
	virtual void visit(EchoNode* echo_node);

	virtual void visit(PrimitiveTypeNode* primitive_type_node);
	
	virtual ~Visitor() = default;
};