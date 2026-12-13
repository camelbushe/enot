#include "runtime/nodes/type.hpp"
#include "runtime/visitor.hpp"

struct Token;

void PrimitiveTypeNode::accept(Visitor* visitor) {
	visitor->visit(this);
}

PrimitiveTypeNode::PrimitiveTypeNode(const Token* identifier_token) : 
	identifier_token(identifier_token) {}