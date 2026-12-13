#pragma once

#include <memory>
#include <vector>

#include "node.hpp"

struct ProgramNode : Node {
	std::vector<std::unique_ptr<Node>> nodes;

	void accept(Visitor* visitor) override;

	ProgramNode(std::vector<std::unique_ptr<Node>> nodes);
};