#include <vector>
#include <memory>

#include "configuration/configuration.hpp"
#include "configuration/arguments_manager.hpp"
#include "printer.hpp"
#include "source_manager.hpp"
#include "diagnostic_manager.hpp"
#include "runtime/lexer.hpp"
#include "runtime/compiler/compiler.hpp"
#include "runtime/virtual_machine.hpp"
#include "runtime/semantic_analizer.hpp"
#include "runtime/compiler/bytecode_builder.hpp"
#include "runtime/parser.hpp"

struct Node;


int main(int argc, char* argv[]) {
	ArgumentsManager arguments_manager;
	ParseResult parse_result = arguments_manager.parse(argc, argv);

	Configuration configuration;

	arguments_manager.set(configuration, parse_result);

	Printer printer(
		configuration.printer
	);

	SourceManager source_manager(printer);
	source_manager.load(configuration.path);

	DiagnosticManager diagnostic_manager(
		source_manager, 
		printer, 
		configuration.diagnostic_manager
	);

	Lexer lexer(source_manager.get_source(), diagnostic_manager);
	std::vector<Token> tokens = lexer.tokenize();		

	Parser parser(tokens, diagnostic_manager);
	std::unique_ptr<Node> program_node = parser.parse();

	SemanticAnalizer sematic_analizer(diagnostic_manager);
	sematic_analizer.run(program_node);

	Compiler compiler(printer);
	Chunk chunk = compiler.compile(program_node);
	
	VirtualMachine virtual_machine(
		chunk, 
		printer, 
		configuration.virtual_machine
	);
	virtual_machine.execute();

	return 0;
}