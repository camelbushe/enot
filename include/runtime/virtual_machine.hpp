#pragma once

#include <stddef.h>
#include <stdint.h>
#include <vector>
#include <string>
#include <utility>

#include "printer.hpp"
#include "compiler/compiler.hpp"
#include "runtime/compiler/bytecode_builder.hpp"

class Printer;

struct VirtualMachineConfiguration {
	bool show_execution = false;
};

class VirtualMachine {
private:
	const VirtualMachineConfiguration& configuration;
	Printer& printer;

	Chunk chunk;
	std::vector<Constant> stack;
	size_t byte_pointer = 0;

	Constant pop_constant();
	uint16_t back_bytecode();

	template <typename T>
	T pop_stack();
	template <typename T>
	T back_stack();
	void push_stack(Constant value);
	
	void advice();
	void system_call(SystemCall call);
	
public:
	void execute();

	VirtualMachine(
		Chunk chunk, 
		Printer& printer, 
		const VirtualMachineConfiguration& configuration
	);
};

template <typename T>
T VirtualMachine::pop_stack() {
	return std::get<T>(pop_constant());
}

template <typename T>
T VirtualMachine::back_stack() {
	return std::get<T>(stack.back());
}