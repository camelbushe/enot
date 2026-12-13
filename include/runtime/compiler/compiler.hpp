#pragma once

#include <stddef.h>
#include <iostream>
#include <cstdint>
#include <vector>
#include <unordered_map>
#include <memory>
#include <string_view>

#include "runtime/visitor.hpp"
#include "runtime/parser.hpp"
#include "runtime/lexer.hpp"
#include "runtime/compiler/bytecode_builder.hpp"
#include "runtime/compiler/type_caster.hpp"
#include "runtime/semantic_analizer.hpp"

class Printer;
enum class JumpKind;
struct Node;
struct Token;

struct Variable {
	std::string_view identifier;
	size_t address;
	size_t scope_depth;
};

struct Jump {
	JumpKind kind;
	size_t address;
};

struct LoopContext {
	const Token* identifier;
	size_t continue_address;
	size_t break_address;
};

class Compiler : public Visitor {
private:
	Printer& printer;
	BytecodeBuilder builder;
	TypeCaster caster;
	size_t scope_depth = 0;
	std::vector<size_t> scope_variable_count;
	std::vector<Variable> variables;
	std::vector<std::vector<Jump>> unnamed_jumps;
	std::unordered_map<std::string_view, std::vector<Jump>> named_jumps;

	size_t get_address(std::string_view identifier);
	
	void register_jump(const Token* identifier,Jump jump);
	void initialize_jumps(const Token* identifier);
	void clear_jumps(const LoopContext& context);
	void expand_scope();
	void narrow_scope();

	void initialize_cast_table();

public:
	void visit(ProgramNode* program_node);

	void visit(BinaryExpressionNode* binary_expression_node);
	void visit(PrefixExpressionNode* prefix_expression_node);
	void visit(IdentifierNode* identifier_node);
	void visit(LiteralNode* literal_node);
	void visit(TypeCastNode* type_cast_node);

	void visit(ConstantDeclarationNode* constant_declaration);
	void visit(VariableDeclarationNode* variable_declaration_node);
	void visit(IdentifierAssigmentNode* identifier_assigment_node);
	void visit(BlockNode* block_node);
	void visit(IfConditionNode* if_condition_node);
	void visit(WhileLoopNode* while_loop_node);
	void visit(ForLoopNode* for_loop_node);
	void visit(RepeatLoopNode* repeat_node_loop);
	void visit(BreakJumpNode* break_node);
	void visit(ContinueJumpNode* continue_jump_node);
	void visit(EchoNode* echo_node);
	
	Chunk compile(const std::unique_ptr<Node>& root);

	Compiler(Printer& printer);
};
