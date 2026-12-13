#pragma once

#include <memory>

#include "runtime/lexer.hpp"
#include "node.hpp"
#include "runtime/type_system/types.hpp"

struct Token;
struct Type;

struct TypeNode : Node {
	std::shared_ptr<Type> type;
};

// Переименовать на Primitive
struct PrimitiveTypeNode : TypeNode {
	const Token* identifier_token;

	void accept(Visitor* visitor) override;

	PrimitiveTypeNode(const Token* identifier);
};

