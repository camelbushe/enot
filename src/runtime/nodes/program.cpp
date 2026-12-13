#include "runtime/nodes/program.hpp"

#include <utility>

#include "runtime/visitor.hpp"

struct Node;

void ProgramNode::accept(Visitor* visitor) {
	visitor->visit(this);
}
ProgramNode::ProgramNode(std::vector<std::unique_ptr<Node>> nodes) : 
	nodes(std::move(nodes)) {};