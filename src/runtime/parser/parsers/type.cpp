#include <memory>
#include <vector>

#include "runtime/parser.hpp"
#include "runtime/nodes/type.hpp"
#include "runtime/lexer.hpp"

std::unique_ptr<PrimitiveTypeNode> Parser::primitive_type() {
	require({TokenType::IDENTIFIER}, "Expected type name");	
	return std::make_unique<PrimitiveTypeNode>(&advice());
}