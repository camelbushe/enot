#pragma once

#include "source_manager.hpp"

class Visitor;

struct Node {
	virtual void accept(Visitor* visitor) = 0;
	virtual ~Node() = default;
	Span span;
};