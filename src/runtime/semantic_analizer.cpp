#include <iostream>
#include <memory>
#include <optional>
#include <unordered_map>
#include <utility>

#include "runtime/semantic_analizer.hpp"
#include "runtime/lexer.hpp"
#include "runtime/nodes/node.hpp"
#include "runtime/nodes/program.hpp"
#include "runtime/nodes/expression.hpp"
#include "runtime/nodes/statement.hpp"
#include "runtime/nodes/type.hpp"
#include "runtime/type_system/types.hpp"
#include "runtime/type_system/helpers.hpp"
#include "runtime/type_system/traits.hpp"
#include "diagnostic_manager.hpp"
#include "source_manager.hpp"


bool LoopAnalyzer::has_active_loop() {
    return loop_count > 0;
}

bool LoopAnalyzer::is_name_using(std::string_view name) {
    return loop_names.contains(name);
}

void LoopAnalyzer::enter(const Token* identifier) {
    loop_count++;

    if (!identifier) {
        return;
    }

    if (is_name_using(identifier->value)) {
        diagnostic_manager.error(
            identifier->span,
            "Loop name has already used"
        );
    }

    loop_names.insert(identifier->value);
}

void LoopAnalyzer::exit(const Token* identifier) {
    loop_count--;

    if (identifier) {
        loop_names.erase(identifier->value);
    }
}

void LoopAnalyzer::analyze_jump(Span jump_span, const Token* identifier) {
    if (!has_active_loop()) {
        diagnostic_manager.error(
            jump_span,
            "This statement cannot be used here because there are no active loops"
        );
    }

    if (!identifier) {
        return;
    }

    if (!is_name_using(identifier->value)) {
        diagnostic_manager.error(
            identifier->span,
            "Udeclared loop identifier"
        );
    }
}

LoopAnalyzer::LoopAnalyzer(DiagnosticManager& diagnostic_manager) :
    diagnostic_manager(diagnostic_manager) {}

std::optional<Identifier> SemanticAnalizer::get_identifier(
    std::string_view identifier
) {
    for (int i = identifiers.size() - 1; i >= 0; i--) {
        if (identifiers[i].identifier == identifier) {
            return identifiers[i];
        }
    }

    return std::nullopt;
}

bool SemanticAnalizer::is_in_current_block(std::string_view identifier) {
    bool is_in_block = false;

    for (int i = identifiers.size() - 1; i >= 0; i--) {
        if (
            (identifiers[i].identifier == identifier) && 
            identifiers[i].scope_depth == scope_depth
        ) {
            is_in_block = true;
        }
    }

    return is_in_block;
}

void SemanticAnalizer::expand_scope() {
    scope_depth++;
}

void SemanticAnalizer::narrow_scope() {
    for (int i = identifiers.size() - 1; i >= 0; i--) {
		if (identifiers[i].scope_depth == scope_depth) {
			identifiers.pop_back();
		}
	}

    scope_depth--;
}

void SemanticAnalizer::visit(ProgramNode* program_node) {
    for (int i = 0; i < program_node->nodes.size(); i++) {
		program_node->nodes[i]->accept(this);
	}
}

void SemanticAnalizer::visit(PrefixExpressionNode* prefix_expression_node) {
    prefix_expression_node->operand->accept(this);

    std::optional<ResolvedTrait> resolved = trait_registry.prefix.resolve(
        prefix_expression_node->operator_token->type,
        prefix_expression_node->operand->type
    );

    if (!resolved) {
        diagnostic_manager.error(
            prefix_expression_node->operand->span, 
            "Operator types are incompatible"
        );
    }

    prefix_expression_node->type = resolved->type;
    prefix_expression_node->operation_kind = resolved->operation_kind;
}

void SemanticAnalizer::visit(BinaryExpressionNode* binary_expression_node) {
    binary_expression_node->left_operand->accept(this);
	binary_expression_node->right_operand->accept(this);

    std::optional<ResolvedTrait> resolved = trait_registry.binary.resolve(
        binary_expression_node->operator_token->type,
        binary_expression_node->left_operand->type,
        binary_expression_node->right_operand->type
    );

    if (!resolved) {
        diagnostic_manager.error(
            binary_expression_node->operator_token->span, 
            "Operator types are incompatible"
        );
    }

    binary_expression_node->type = resolved->type;
    binary_expression_node->operation_kind = resolved->operation_kind;

}    

void SemanticAnalizer::visit(IdentifierNode* identifier_node) {
    std::optional<Identifier> identifier = get_identifier(
        identifier_node->identifier_token->value
    );

    if (!identifier) {
        diagnostic_manager.error(
            identifier_node->span,
            "Undeclared identifier"
        );
    }

    identifier_node->type =  std::move(identifier->type);
}

void SemanticAnalizer::visit(LiteralNode* literal_node) {
    switch (literal_node->value_token->type) {
    case TokenType::LITERAL_NUMBER:
        literal_node->type = std::make_shared<PrimitiveType>(TypeKind::NUMBER);
        break;
    case TokenType::LITERAL_STRING:
        literal_node->type = std::make_shared<PrimitiveType>(TypeKind::STRING);;
        break;
    case TokenType::LITERAL_BOOLEAN:
        literal_node->type = std::make_shared<PrimitiveType>(TypeKind::BOOLEAN);;
        break;
    }
}

void SemanticAnalizer::visit(TypeCastNode* type_cast_node) {
    type_cast_node->left_operand->accept(this);
    type_cast_node->right_operand->accept(this);

    type_cast_node->type = type_cast_node->right_operand->type;

    if (
        type_cast_node->operator_token->type == 
        TokenType::OPERATOR_HARD_TYPE_CAST
    ) {
        diagnostic_manager.warning(
            type_cast_node->span,
            "Hard type casting is not recommended, as it can lead to undefined behavior"
        );
    }
}

void SemanticAnalizer::visit(ConstantDeclarationNode* constant_declaration_node) {
    constant_declaration_node->value->accept(this);
    constant_declaration_node->type->accept(this);

    if (is_in_current_block(
        constant_declaration_node->identifier_token->value
    )) {
        diagnostic_manager.error(
            constant_declaration_node->identifier_token->span,
            "Constant has already exist"
        );
    }

    if (
        !compare_types(
            constant_declaration_node->type->type, 
            constant_declaration_node->value->type
        )
    ) {
        diagnostic_manager.error(
            constant_declaration_node->type->span,
            "Constant type is incompatable with value type"
        );
    }
   
    identifiers.push_back({
        constant_declaration_node->identifier_token->value,
        scope_depth,
        std::move(constant_declaration_node->type->type),
        IdentifierKind::CONSTANT
    });
}

void SemanticAnalizer::visit(VariableDeclarationNode* variable_declaration_node) {
    variable_declaration_node->value->accept(this);
    variable_declaration_node->type->accept(this);

    if (is_in_current_block(
        variable_declaration_node->identifier_token->value
    )) {
        diagnostic_manager.error(
            variable_declaration_node->identifier_token->span,
            "Variable has already exists"
        );
    }

    if (
        !compare_types(
            variable_declaration_node->value->type, 
            variable_declaration_node->type->type
        )
    ) {
        diagnostic_manager.error(
            variable_declaration_node->type->span,
            "Variable type is incompatable with value type"
        );
    }

    identifiers.push_back({
        variable_declaration_node->identifier_token->value,
        scope_depth,
        std::move(variable_declaration_node->type->type),
        IdentifierKind::VARIABLE
    });
}

void SemanticAnalizer::visit(IdentifierAssigmentNode* identifier_assigment_node) {
    identifier_assigment_node->value->accept(this);

    std::optional<Identifier> identifier = get_identifier(
        identifier_assigment_node->identifier_token->value
    );

    if (!identifier) {
        diagnostic_manager.error(
            identifier_assigment_node->identifier_token->span,
            "Undeclared identifier"
        );
    }

    if (identifier->kind == IdentifierKind::CONSTANT) {
        diagnostic_manager.error(
            identifier_assigment_node->identifier_token->span,
            "Redifining a constant"
        );
    }

    if (
        !compare_types(
            identifier->type, 
            identifier_assigment_node->value->type
        )
    ) {
        diagnostic_manager.error(
            identifier_assigment_node->identifier_token->span,
            "Variable type is incompatable with value type"
        );
    }
}

void SemanticAnalizer::visit(BlockNode* block_node) {
    expand_scope();

    for (int i = 0; i < block_node->constructions.size(); i++) {
        block_node->constructions[i]->accept(this);
    }

    narrow_scope();
}

void SemanticAnalizer::visit(IfConditionNode* if_condition_node) {
    if_condition_node->condition->accept(this);

    if (if_condition_node->condition->type->kind != TypeKind::BOOLEAN) {
        diagnostic_manager.error(
            if_condition_node->condition->span,
            "Expected boolean expression"
        );
    }

    if_condition_node->body->accept(this);

    if (if_condition_node->else_body) {
        if_condition_node->else_body->accept(this);
    }
}

void SemanticAnalizer::visit(WhileLoopNode* while_loop_node) {
    loop_analyzer.enter(while_loop_node->identifier_token);

    while_loop_node->condition->accept(this);
    while_loop_node->body->accept(this);


    if (while_loop_node->condition->type->kind != TypeKind::BOOLEAN) {
        diagnostic_manager.error(
            while_loop_node->condition->span,
            "Expected boolean expression"
        );
    }

    loop_analyzer.exit(while_loop_node->identifier_token);

    if (while_loop_node->else_body) {
        while_loop_node->else_body->accept(this);
    }
}

void SemanticAnalizer::visit(ForLoopNode* for_loop_node) {
    loop_analyzer.enter(for_loop_node->identifier_token);

    expand_scope();

    for_loop_node->initializer->accept(this);
    for_loop_node->condition->accept(this);

    if (for_loop_node->condition->type->kind != TypeKind::BOOLEAN) {
        diagnostic_manager.error(
            for_loop_node->condition->span,
            "Expected boolean expression"
        );
    }

    for_loop_node->step->accept(this);
    for_loop_node->body->accept(this);

    loop_analyzer.exit(for_loop_node->identifier_token);

    if (for_loop_node->else_body) {
        for_loop_node->else_body->accept(this);
    }

    narrow_scope();
}

void SemanticAnalizer::visit(RepeatLoopNode* repeat_loop_node) {
    loop_analyzer.enter(repeat_loop_node->identifier_token);

    repeat_loop_node->iterations->accept(this);

    if (repeat_loop_node->iterations->type->kind != TypeKind::NUMBER) {
        diagnostic_manager.error(
            repeat_loop_node->iterations->span,
            "Expected number expression"
        );
    }

    repeat_loop_node->body->accept(this);

    loop_analyzer.exit(repeat_loop_node->identifier_token);

    if (repeat_loop_node->else_body) {
        repeat_loop_node->else_body->accept(this);
    }
}

void SemanticAnalizer::visit(BreakJumpNode* break_jump_node) {
    loop_analyzer.analyze_jump(
        break_jump_node->span, 
        break_jump_node->loop_identifier_token
    );
}

void SemanticAnalizer::visit(ContinueJumpNode* continue_jump_node) {
    loop_analyzer.analyze_jump(
        continue_jump_node->span, 
        continue_jump_node->loop_identifier_token
    );
}

void SemanticAnalizer::visit(EchoNode* echo_node) {
    echo_node->text->accept(this);
}

std::unordered_map<std::string_view, TypeKind> type_names = {
    {"number", TypeKind::NUMBER},
    {"string", TypeKind::STRING},
    {"boolean", TypeKind::BOOLEAN}
};

void SemanticAnalizer::visit(PrimitiveTypeNode* primitive_type_node) {
    
    std::string_view type_name = primitive_type_node->identifier_token->value;
 
    if (!type_names.contains(type_name)) {
        std::cout << type_name << std::endl;
        diagnostic_manager.error(
            primitive_type_node->identifier_token->span,
            "Udefined type name"
        );
    }

    primitive_type_node->type = std::make_unique<PrimitiveType>(
        type_names[type_name]
    );
}

void SemanticAnalizer::run(const std::unique_ptr<Node>& root) {
    root->accept(this);
} 

SemanticAnalizer::SemanticAnalizer(
    DiagnosticManager& diagnostic_manager
) : 
    diagnostic_manager(diagnostic_manager),
    loop_analyzer(diagnostic_manager) {};