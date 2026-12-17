#include <cmath>
#include <format>
#include <string>
#include <charconv>
#include <compare>
#include <iostream>
#include <system_error>
#include <variant>

#include "runtime/virtual_machine.hpp"
#include "printer.hpp"

uint16_t VirtualMachine::back_bytecode() {
	return chunk.bytecode[byte_pointer];
}

Constant VirtualMachine::pop_stack() {
	auto value = stack.back();
	stack.pop_back();

	return value;
}

void VirtualMachine::push_stack(Constant value) {
	stack.push_back(value);
}

void VirtualMachine::advice() {
	byte_pointer++;
}

void VirtualMachine::system_call(SystemCall call) {
	switch (call) {
	case SystemCall::PRINT_NUMBER:
		std::cout << pop_stack<double>() << '\n';
		break;
	case SystemCall::PRINT_STRING:
		std::cout << pop_stack<std::string>() << '\n';
		break;
	case SystemCall::PRINT_BOOLEAN:
		std::cout << pop_stack<bool>() << '\n';
		break;
	}
	
	advice();
}

void VirtualMachine::execute() {
	while(true) {
		OperationCode operation_code = static_cast<OperationCode>(back_bytecode());

		if (configuration.show_execution) {
			std::string message = "Executing address: ";
			message += std::to_string(byte_pointer);
			message += " with walue ";
			message += std::to_string(static_cast<int>(operation_code));

			printer.note(message);

			std::cout << "Stack state with " << chunk.variables_count << " variables: ";
			for (int i = 0; i < stack.size(); i++) {
				std::visit([](const auto& arg) {
        			std::cout << arg << " ";
    			}, stack[i]);
			}
			std::cout << '\n';
		}

		switch (operation_code) {
		case OperationCode::LOAD_CONSTANT: {
			advice();
			push_stack(chunk.constants[back_bytecode()]);
			advice();
		}
		break;
		case OperationCode::STORE_CONSTANT: {
			advice();
			chunk.constants[back_bytecode()] = pop_stack();
			advice();
		}
		break;
		case OperationCode::LOAD_VARIABLE: {
			advice();
			auto index = back_bytecode();
			std::cout << "LOAD_VARIABLE: index=" << static_cast<int>(index) << ", stack.size()=" << stack.size() << '\n';
			push_stack(stack[back_bytecode()]);
			advice();
		}
		break;
		case OperationCode::STORE_VARIABLE: {
			advice();
			stack[back_bytecode()] = pop_stack();
			advice();
		}
		break;
		case OperationCode::ADD: {
			double b = pop_stack<double>();
			double a = pop_stack<double>();

			push_stack(a + b);

			advice();
		}
		break;
		case OperationCode::SUBSTRACT: {
			double b = pop_stack<double>();
			double a = pop_stack<double>();

			push_stack(a - b);

			advice();
		}
		break;
		case OperationCode::MULTIPLY: {
			double b = pop_stack<double>();
			double a = pop_stack<double>();

			push_stack(a * b);

			advice();
		}
		break;
		case OperationCode::DIVIDE: {
			double b = pop_stack<double>();
			double a = pop_stack<double>();

			push_stack(a / b);

			advice();
		}
		break;
		case OperationCode::RAISE_POWER: {
			double b = pop_stack<double>();
			double a = pop_stack<double>();

			push_stack(std::pow(a, b));

			advice();
		}
		break;
		case OperationCode::CONCATENATE: {
			std::string b(pop_stack<std::string>());
			std::string a(pop_stack<std::string>());

			push_stack(a + b);

			advice();
		}
		break;
		case OperationCode::MULTIPLY_STRING: {
			int count = pop_stack<double>();
			std::string string(pop_stack<std::string>());

			std::string result;
			for (int i = 0; i < count; i++) {
				result += string;
			}

			push_stack(result);

			advice();
		}
		break;
		case OperationCode::EQUAL: {
			Constant b = pop_stack();
			Constant a = pop_stack();

			push_stack(a == b);

			advice();
		}
		break;
		case OperationCode::NOT_EQUAL: {
			Constant b = pop_stack();
			Constant a = pop_stack();

			push_stack(a != b);

			advice();
		}
		break;
		case OperationCode::GREATER: {
			Constant b = pop_stack();
			Constant a = pop_stack();

			push_stack(a > b);

			advice();
		}
		break;
		case OperationCode::LESS: {
			Constant b = pop_stack();
			Constant a = pop_stack();

			push_stack(a < b);

			advice();
		}
		break;
		case OperationCode::GREATER_OR_EQUAL: {
			Constant b = pop_stack();
			Constant a = pop_stack();

			push_stack(a >= b);

			advice();
		}
		break;
		case OperationCode::LESS_OR_EQUAL: {
			Constant b = pop_stack();
			Constant a = pop_stack();

			push_stack(a <= b);

			advice();
		}
		break;
		case OperationCode::AND: {
			auto b = pop_stack<bool>();
			auto a = pop_stack<bool>();

			push_stack(a && b);

			advice();
		}
		break;
		case OperationCode::OR: {
			auto b = pop_stack<bool>();
			auto a = pop_stack<bool>();

			push_stack(a || b);

			advice();
		}
		break;
		case OperationCode::NOT: {
			auto a = pop_stack<bool>();

			push_stack(!a);

			advice();
		}
		break;
		case OperationCode::NUMBER_TO_STRING: {
			push_stack(
				std::format("{}", pop_stack<double>())
			);
			
			advice();
		}
		break;
		case OperationCode::NUMBER_TO_BOOLEAN: {
			push_stack(bool(pop_stack<double>()));
			advice();
		}
		break;
		case OperationCode::STRING_TO_NUMBER: {
			std::string string = pop_stack<std::string>();

			double value;
        	auto [ptr, ec] = std::from_chars(
            	string.data(),
            	string.data() + string.size(),
            	value
        	);

        	ec == std::errc() && ptr == string.data() + string.size() ?
				push_stack(std::stod(string)) :
				push_stack(0.0);

			advice();
		}
		break;
		case OperationCode::STRING_TO_BOOLEAN: {
			std::string string = pop_stack<std::string>();

			if (string == "false" || string.length() == 0) {
				push_stack(false);
			} else { 
				push_stack(true);
			}
			
			advice();
		}
		break;
		case OperationCode::BOOLEAN_TO_NUMBER: {
			push_stack(pop_stack<bool>() + 0.0);	
			advice();
		}
		break;
		case OperationCode::BOOLEAN_TO_STRING: {
			if (pop_stack<bool>()) {
				push_stack("true");
			} else {
				push_stack("false");
			}

			advice();
		}
		break;
		case OperationCode::JUMP_IF_FALSE: {
			advice();
			if (!pop_stack<bool>()) {
				byte_pointer = back_bytecode();
				break;
			}
			advice();
		}
		break;
		case OperationCode::JUMP_IF_TRUE: {
			advice();
			if (pop_stack<bool>()) {
				byte_pointer = back_bytecode();
				break;
			}
			advice();
		}
		break;
		case OperationCode::JUMP: {
			advice();
			byte_pointer = back_bytecode();
		}
		break;
		case OperationCode::SYSTEM_CALL: {
			advice();
			system_call(static_cast<SystemCall>(back_bytecode()));
		}
		break;
		case OperationCode::EXIT:
			return;
		}
	} 
}

VirtualMachine::VirtualMachine(
	Chunk chunk, 
	Printer& printer, 
	const VirtualMachineConfiguration& configuration
) : 
	printer(printer),
	configuration(configuration)
{
	this->chunk = chunk;
	stack.resize(stack.size() + this->chunk.variables_count);

	std::string bytecode = "Bytecode: ";
	for (auto byte : chunk.bytecode) {
		bytecode += std::to_string(byte) + " ";
	}
	printer.note(bytecode);
}