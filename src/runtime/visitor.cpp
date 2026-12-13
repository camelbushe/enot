#include "runtime/visitor.hpp"

void Visitor::visit(ProgramNode* program_node) {};

void Visitor::visit(BinaryExpressionNode* binary_expression_node) {};
void Visitor::visit(PrefixExpressionNode* prefix_expression_node) {};
void Visitor::visit(IdentifierNode* identifier_node) {};
void Visitor::visit(LiteralNode* literal_node) {};
void Visitor::visit(TypeCastNode* type_cast_node) {};

void Visitor::visit(ConstantDeclarationNode* constant_declaration_node) {};
void Visitor::visit(VariableDeclarationNode* variable_declaration_node) {};
void Visitor::visit(IdentifierAssigmentNode* identifier_assigment_node) {};
void Visitor::visit(BlockNode* block_node) {};
void Visitor::visit(IfConditionNode* if_condition_node) {};
void Visitor::visit(WhileLoopNode* while_loop_node) {};
void Visitor::visit(ForLoopNode* for_loop_node) {};
void Visitor::visit(RepeatLoopNode* repeat_loop_node) {};
void Visitor::visit(JumpNode* jump_node) {};
void Visitor::visit(BreakJumpNode* break_jump_node) {};
void Visitor::visit(ContinueJumpNode* continue_jump_node) {};
void Visitor::visit(EchoNode* echo_node) {};

void Visitor::visit(PrimitiveTypeNode* primitive_type_node) {};