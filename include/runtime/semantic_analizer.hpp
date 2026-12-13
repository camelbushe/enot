#pragma once

#include <stddef.h>
#include <vector>
#include <unordered_map>
#include <string>
#include <memory>
#include <optional>
#include <set>
#include <string_view>

#include "lexer.hpp"
#include "diagnostic_manager.hpp"
#include "visitor.hpp"
#include "type_system/types.hpp"
#include "type_system/traits.hpp"

struct Token;
struct Node;
class DiagnosticManager;
struct Span;

enum class IdentifierKind {
	VARIABLE,
	CONSTANT
};

enum class JumpKind {
    BREAK,
    CONTINUE
};

struct Identifier {
    std::string_view identifier;
	size_t scope_depth;
    TypePointer type;
    IdentifierKind kind;
};

struct LoopAnalyzer {
private:
    DiagnosticManager& diagnostic_manager;
    std::set<std::string_view> loop_names;
    int loop_count = 0;
    bool is_in_loop;

public:
    bool has_active_loop();
    bool is_name_using(std::string_view name);

    void enter(const Token* identifier);
    void exit(const Token* identifier);

    void analyze_jump(Span jump_span, const Token* identifier);

    LoopAnalyzer(DiagnosticManager& diagnostic_manager);
};

class SemanticAnalizer : Visitor {
private:
    DiagnosticManager& diagnostic_manager;
    LoopAnalyzer loop_analyzer;

    TraitRegistry trait_registry;
    size_t scope_depth = 0;
    std::vector<Identifier> identifiers;

    std::optional<Identifier> get_identifier(std::string_view identifier);
    bool is_in_current_block(std::string_view identifier);
    void expand_scope();
    void narrow_scope();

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
    void visit(RepeatLoopNode* repeat_loop_node);
    void visit(BreakJumpNode* break_jump_node);
    void visit(ContinueJumpNode* continue_jump_node);
    void visit(EchoNode* echo_node);

    void visit(PrimitiveTypeNode* primitive_type_node);

    void run(const std::unique_ptr<Node>& root);

    SemanticAnalizer(DiagnosticManager& diagnostic_manager);
};