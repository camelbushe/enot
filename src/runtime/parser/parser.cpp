#include <utility>
#include <vector>

#include "runtime/parser.hpp"

class DiagnosticManager;
struct Token;

Parser::Parser(
	std::vector<Token> tokens, 
	DiagnosticManager& diagnostic_manager
):
	tokens(std::move(tokens)),
	diagnostic_manager(diagnostic_manager) {}