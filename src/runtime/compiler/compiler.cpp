#include <string>
#include <string_view>
#include <initializer_list>

#include "runtime/compiler/compiler.hpp"
#include "runtime/nodes/program.hpp"
#include "runtime/nodes/expression.hpp"
#include "runtime/nodes/statement.hpp"
#include "runtime/nodes/type.hpp"
#include "printer.hpp"
#include "runtime/lexer.hpp"
#include "runtime/nodes/node.hpp"
#include "runtime/semantic_analizer.hpp"
#include "runtime/type_system/types.hpp"

size_t Compiler::get_address(std::string_view identifier) {
	size_t address;
	for (int i = variables.size() - 1; i >= 0; i--) {
		if (variables[i].identifier == identifier) {
			address = variables[i].address;
			break;
		}
	}
	return address;
}

void Compiler::register_jump(
	const Token* identifier,
	Jump jump
) {
	unnamed_jumps.back().push_back(jump);

	if (identifier) {
		named_jumps[identifier->value].push_back(jump);
	}
}

void Compiler::initialize_jumps(
	const Token* identifier
) {
	unnamed_jumps.push_back({});

	if (identifier) {
		named_jumps[identifier->value] = {};
	}
}

void Compiler::clear_jumps(const LoopContext& context) {
	auto patch = [&](std::vector<Jump> jumps) {
		for (Jump jump : jumps) {
			if (jump.kind == JumpKind::BREAK) {
				builder.patch(jump.address, context.break_address);
				continue;
			}

			builder.patch(jump.address, context.continue_address);
		}
	};

	patch(unnamed_jumps.back());
	unnamed_jumps.pop_back();

	if (context.identifier) {
		std::string_view identifier = context.identifier->value;
		
		patch(named_jumps[identifier]);
		named_jumps.erase(identifier);
	}
}

void Compiler::expand_scope() {
	scope_depth++;

	// Расчёт выделения места на стеке для переменных
	if (scope_variable_count.size() <= scope_depth) {
		scope_variable_count.resize(scope_variable_count.size() + 1);
	}

	if (scope_depth > 0) {
		scope_variable_count[scope_depth] = 
			scope_variable_count[scope_depth - 1];
	}
}

void Compiler::narrow_scope() {
	for (int i = variables.size() - 1; i >= 0; i--) {
		if (variables[i].scope_depth == scope_depth) {
			variables.erase(variables.begin() + i);
		}
	}

	scope_depth--;
}


void Compiler::visit(ProgramNode* program_node) {
	printer.note("Compiling ProgramNode");
	for (int i = 0; i < program_node->nodes.size(); i++) {
		program_node->nodes[i]->accept(this);
	}
}

void Compiler::visit(BinaryExpressionNode* binary_expression_node) {
	printer.note("Compiling BinaryExpressionNode");

	binary_expression_node->left_operand->accept(this);
	binary_expression_node->right_operand->accept(this);

	if (binary_expression_node->operation_kind == OperationKind::IMPLICATION) {
		builder.emit(OperationCode::NOT);
		builder.emit(OperationCode::AND);
		builder.emit(OperationCode::NOT);
		return;
	}

	OperationCode operation_code;

	switch (binary_expression_node->operation_kind) {
	case OperationKind::ADD:
		operation_code = OperationCode::ADD;
		break;
	case OperationKind::CONCATENATE:
		operation_code = OperationCode::CONCATENATE;
		break;
	case OperationKind::SUBSTRUCT:
		operation_code = OperationCode::SUBSTRACT;
		break;
	case OperationKind::MULTIPLY:
		operation_code = OperationCode::MULTIPLY;
		break;
	case OperationKind::MULTIPLY_STRING:
		operation_code = OperationCode::MULTIPLY_STRING;
		break;
	case OperationKind::DIVIDE:
		operation_code = OperationCode::DIVIDE;
		break;
	case OperationKind::RAISE_POWER:
		operation_code = OperationCode::RAISE_POWER;
		break;
	case OperationKind::EQUAL:
		operation_code = OperationCode::EQUAL;
		break;
	case OperationKind::NOT_EQUAL:
		operation_code = OperationCode::NOT_EQUAL;
		break;
	case OperationKind::GREATER:
		operation_code = OperationCode::GREATER;
		break;
	case OperationKind::LESS:
		operation_code = OperationCode::LESS;
		break;
	case OperationKind::GREATER_OR_EQUAL:
		operation_code = OperationCode::GREATER_OR_EQUAL;
		break;
	case OperationKind::LESS_OR_EQUAL:
		operation_code = OperationCode::LESS_OR_EQUAL;
		break;
	case OperationKind::LOGICAL_AND:
		operation_code = OperationCode::AND;
		break;
	case OperationKind::LOGICAL_OR:
		operation_code = OperationCode::OR;
		break;	
	}

	builder.emit(operation_code);
}

void Compiler::visit(PrefixExpressionNode* prefix_expression_node) {
	printer.note("Compiling PrefixExpressionNode");
	prefix_expression_node->operand->accept(this);

	OperationCode operation_code;

	switch (prefix_expression_node->operation_kind) {
	case OperationKind::LOGICAL_NOT:
		operation_code = OperationCode::NOT;
		break;
	case OperationKind::NEGATION:
		builder.emit(OperationCode::LOAD_CONSTANT);
		builder.add_constant(-1.0);
		operation_code = OperationCode::MULTIPLY;
		break;
	}
	
	builder.emit(operation_code);
}

void Compiler::visit(IdentifierNode* identifier_node) {
	printer.note("Compiling IdentifierNode");

	builder.emit(OperationCode::LOAD_VARIABLE);
	builder.emit(get_address(identifier_node->identifier_token->value));
}

void Compiler::visit(LiteralNode* literal_node) {
	printer.note("Compiling LiteralNode");
	builder.emit(OperationCode::LOAD_CONSTANT);
	
	Token token = *literal_node->value_token;

	std::string stringified_value = std::string(token.value);
	
	switch(token.type) {
	case TokenType::LITERAL_NUMBER:
		builder.add_constant(std::stod(stringified_value));
		break;
	case TokenType::LITERAL_STRING:
		builder.add_constant(std::string(token.value));
		break;
	default:
		if (stringified_value == "true") {
			builder.add_constant(true);
		} else {
			builder.add_constant(false);
		}
	}
}

void Compiler::visit(ConstantDeclarationNode* constant_declaration_node) {
	printer.note("Compiling ConstantDeclarationNode");
	constant_declaration_node->value->accept(this);

	builder.emit(OperationCode::STORE_VARIABLE);
	builder.emit(scope_variable_count[scope_depth]);

	// Наверное стоит указать scope_depth как переменной
	variables.push_back({
		constant_declaration_node->identifier_token->value,
		scope_variable_count[scope_depth],
	});

	scope_variable_count[scope_depth]++;
}

void Compiler::visit(VariableDeclarationNode* variable_declaration_node) {
	printer.note("Compiling VariableDeclarationNode");
	variable_declaration_node->value->accept(this);

	builder.emit(OperationCode::STORE_VARIABLE);
	builder.emit(scope_variable_count[scope_depth]);

	variables.push_back({
		variable_declaration_node->identifier_token->value,
		scope_variable_count[scope_depth],
		scope_depth,
	});

	scope_variable_count[scope_depth]++;
}

void Compiler::visit(IdentifierAssigmentNode* identifier_assigment_node) {
	printer.note("Compiling IdentifierAssigmentNode");
	identifier_assigment_node->value->accept(this);

	builder.emit(OperationCode::STORE_VARIABLE);
	builder.emit(get_address(identifier_assigment_node->identifier_token->value));
}

void Compiler::visit(BlockNode* block_node) {
	printer.note("Compiling BlockNode");
	expand_scope();
	
	for (int i = 0; i < block_node->constructions.size(); i++) {
		block_node->constructions[i]->accept(this);
	}

	narrow_scope();
}

void Compiler::visit(IfConditionNode* if_condition_node) {
	printer.note("Compiling IfConditionNode");
	if_condition_node->condition->accept(this);

	builder.emit(OperationCode::JUMP_IF_FALSE);
	size_t body_address = builder.get_current_address();
	builder.emit(0);

	if_condition_node->body->accept(this);

	builder.emit(OperationCode::JUMP);
	size_t else_body_address = builder.get_current_address();
	builder.emit(0);

	builder.patch_to_current(body_address);

	if (if_condition_node->else_body) {
		if_condition_node->else_body->accept(this);
	}

	builder.patch_to_current(else_body_address);
}

void Compiler::visit(WhileLoopNode* while_loop_node) {
	printer.note("Compiling WhileLoopNode");
	initialize_jumps(while_loop_node->identifier_token);

	size_t loop_start_address = builder.get_current_address();
	while_loop_node->condition->accept(this);

	builder.emit(OperationCode::JUMP_IF_FALSE);
	size_t body_start_address = builder.get_current_address();
	builder.emit(0);

	while_loop_node->body->accept(this);
	while_loop_node->condition->accept(this);

	builder.emit(OperationCode::JUMP_IF_FALSE);
	size_t body_end_address = builder.get_current_address();
	builder.emit(0);

	builder.emit(OperationCode::JUMP);
	builder.emit(loop_start_address);

	builder.patch_to_current(body_start_address);

	if (while_loop_node->else_body) {
		while_loop_node->else_body->accept(this);
	}

	builder.patch_to_current(body_end_address);

	clear_jumps({
		while_loop_node->identifier_token,
		loop_start_address,
		builder.get_current_address()
	});
}

void Compiler::visit(ForLoopNode* for_loop_node) {
	printer.note("Compiling ForLoopNode");
	expand_scope();

	initialize_jumps(for_loop_node->identifier_token);

	for_loop_node->initializer->accept(this);

	size_t condition_address = builder.get_current_address();
	for_loop_node->condition->accept(this);

	builder.emit(OperationCode::JUMP_IF_FALSE);
	size_t body_start_address = builder.get_current_address();
	builder.emit(0);

    for_loop_node->body->accept(this);
	size_t step_address = builder.get_current_address();
	for_loop_node->step->accept(this);

	for_loop_node->condition->accept(this);

	builder.emit(OperationCode::JUMP_IF_FALSE);
	size_t body_end_address = builder.get_current_address();
	builder.emit(0);

	builder.emit(OperationCode::JUMP);
	builder.emit(condition_address);

	builder.patch_to_current(body_start_address);

    if (for_loop_node->else_body) {
        for_loop_node->else_body->accept(this);
    }

	builder.patch_to_current(body_end_address);

	clear_jumps({
		for_loop_node->identifier_token,
		step_address,
		builder.get_current_address()
	});

	narrow_scope();
}

void Compiler::visit(RepeatLoopNode* repeat_loop_node) {
	printer.note("Compiling RepeatLoopNode");
	// Через время я ничего не пойму, что тут написал, сори
	size_t auxilary_variable_address = scope_variable_count[scope_depth];
	scope_variable_count[scope_depth]++;

	initialize_jumps(repeat_loop_node->identifier_token);

	auto load_constant = [&](double value) {
		builder.emit(OperationCode::LOAD_CONSTANT);
		builder.add_constant(value);
	};

	auto strore_variable = [&]() {
		builder.emit(OperationCode::STORE_VARIABLE);
		builder.emit(auxilary_variable_address);
	};

	auto load_variable = [&]() {
		builder.emit(OperationCode::LOAD_VARIABLE);
		builder.emit(auxilary_variable_address);
	};

	auto compute_condition = [&]() {
		load_variable();
		repeat_loop_node->iterations->accept(this);
		builder.emit(OperationCode::LESS);
	};

	load_constant(0);
	strore_variable();
	
	size_t condition_address = builder.get_current_address();
	compute_condition();

	builder.emit(OperationCode::JUMP_IF_FALSE);
	size_t body_start_address = builder.get_current_address();
	builder.emit(0);

	load_variable();
	load_constant(1);
	builder.emit(OperationCode::ADD);
	strore_variable();

	repeat_loop_node->body->accept(this);

	compute_condition();

	builder.emit(OperationCode::JUMP_IF_FALSE);
	size_t body_end_address = builder.get_current_address();
	builder.emit(0);

	builder.emit(OperationCode::JUMP);
	builder.emit(condition_address);

	builder.patch_to_current(body_start_address);

    if (repeat_loop_node->else_body) {
        repeat_loop_node->else_body->accept(this);
    }

	builder.patch_to_current(body_end_address);

	clear_jumps({
		repeat_loop_node->identifier_token,
		condition_address,
		builder.get_current_address()
	});
}

void Compiler::visit(BreakJumpNode* break_jump_node) {
	printer.note("Compiling BreakJumpNode");
	builder.emit(OperationCode::JUMP);

	register_jump(
		break_jump_node->loop_identifier_token,
		{JumpKind::BREAK, builder.get_current_address()}
	);
	
	builder.emit(0);
}

void Compiler::visit(ContinueJumpNode* continue_jump_node) {
	printer.note("Compiling ContinueJumpNode");
	builder.emit(OperationCode::JUMP);

	register_jump(
		continue_jump_node->loop_identifier_token,
		{JumpKind::CONTINUE, builder.get_current_address()}
	);
	
	builder.emit(0);
}

void Compiler::visit(EchoNode* echo_node) {
	printer.note("Compiling EchoNode");
	echo_node->text->accept(this);

	SystemCall call;
	switch (echo_node->text->type->kind) {
	case TypeKind::NUMBER:
		call = SystemCall::PRINT_NUMBER;
	break;
	case TypeKind::STRING:
		call = SystemCall::PRINT_STRING;
	break;
	case TypeKind::BOOLEAN:
		call = SystemCall::PRINT_BOOLEAN;
	break;
	}

	builder.emit(OperationCode::SYSTEM_CALL);
	builder.emit(call);
}

void Compiler::visit(TypeCastNode* type_cast_node) {
	printer.note("Compiling TypeCastNode");
	type_cast_node->left_operand->accept(this);

	if (
		type_cast_node->operator_token->type == 
		TokenType::OPERATOR_HARD_TYPE_CAST
	) {
		return;
	}

	caster.resolve(
		type_cast_node->left_operand->type,
		type_cast_node->right_operand->type
	);
}

Chunk Compiler::compile(const std::unique_ptr<Node>& root) {
	scope_variable_count.push_back(0);

	root->accept(this);

	size_t max_variable_count = 0;
	for (int i = 0; i < scope_variable_count.size(); i++) {
		if (scope_variable_count[i] > max_variable_count) {
			max_variable_count = scope_variable_count[i];
		}
	}

	builder.allocate_variable_space(max_variable_count);

	builder.emit(OperationCode::EXIT);
	
	return builder.get_chunk();
}

void Compiler::initialize_cast_table() {
	caster.register_handler(
		{TypeKind::NUMBER, TypeKind::STRING},
		[](BytecodeBuilder& builder, TypePointer a, TypePointer b) {
			builder.emit(OperationCode::NUMBER_TO_STRING);
		}
	);
	caster.register_handler(
		{TypeKind::NUMBER, TypeKind::BOOLEAN},
		[](BytecodeBuilder& builder, TypePointer a, TypePointer b) {
			builder.emit(OperationCode::NUMBER_TO_BOOLEAN);
		}
	);
	caster.register_handler(
		{TypeKind::STRING, TypeKind::NUMBER},
		[](BytecodeBuilder& builder, TypePointer a, TypePointer b) {
			builder.emit(OperationCode::STRING_TO_NUMBER);
		}
	);
	caster.register_handler(
		{TypeKind::STRING, TypeKind::BOOLEAN},
		[](BytecodeBuilder& builder, TypePointer a, TypePointer b) {
			builder.emit(OperationCode::STRING_TO_BOOLEAN);
		}
	);
	caster.register_handler(
		{TypeKind::BOOLEAN, TypeKind::NUMBER},
		[](BytecodeBuilder& builder, TypePointer a, TypePointer b) {
			builder.emit(OperationCode::BOOLEAN_TO_NUMBER);
		}
	);
	caster.register_handler(
		{TypeKind::BOOLEAN, TypeKind::STRING},
		[](BytecodeBuilder& builder, TypePointer a, TypePointer b) {
			builder.emit(OperationCode::BOOLEAN_TO_STRING);
		}
	);
}

Compiler::Compiler(Printer& printer) : 
	printer(printer), 
	caster(builder) 
{
	initialize_cast_table();
}