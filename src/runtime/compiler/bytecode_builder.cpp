#include "runtime/compiler/bytecode_builder.hpp"

#include <utility>
#include <iostream>

size_t BytecodeBuilder::get_current_address() {
    return chunk.bytecode.size();
}

Chunk BytecodeBuilder::get_chunk() {
    return std::move(chunk);
}

void BytecodeBuilder::allocate_variable_space(size_t size) {
    chunk.variables_count = size;
}

void BytecodeBuilder::add_constant(Constant constant) {
    chunk.constants.push_back(constant);
    emit(constant_pointer);
	constant_pointer++;
}

void BytecodeBuilder::patch(size_t address, size_t value) {
    chunk.bytecode[address] = value;
}

void BytecodeBuilder::patch_to_current(size_t address) {
    patch(address, get_current_address());
}

void BytecodeBuilder::emit(SystemCall system_call) {
    chunk.bytecode.push_back(static_cast<uint16_t>(system_call));
    std::cout << "Emit system call on address: " << chunk.bytecode.size() << " vith value" << static_cast<int>(system_call) << '\n';
}

void BytecodeBuilder::emit(OperationCode operation) {
	chunk.bytecode.push_back(static_cast<uint16_t>(operation));
    std::cout << "Emit operation on address: " << chunk.bytecode.size() << " vith value" << static_cast<int>(operation) << '\n';
}
 
void BytecodeBuilder::emit(int argument) {
	chunk.bytecode.push_back(static_cast<uint16_t>(argument));
    std::cout << "Emit argument on address: " << chunk.bytecode.size() << " vith value" << static_cast<uint16_t>(argument) << '\n';
}