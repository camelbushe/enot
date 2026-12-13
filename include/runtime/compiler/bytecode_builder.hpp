#pragma once

#include <stddef.h>
#include <vector>
#include <variant>
#include <string>
#include <cstdint>

using Constant = std::variant<bool, double, std::string>;

enum class OperationCode {
	LOAD_CONSTANT,
	LOAD_VARIABLE,
	STORE_CONSTANT,
	STORE_VARIABLE,
	ADD,
	CONCATENATE,
	SUBSTRACT,
	MULTIPLY,
	MULTIPLY_STRING,
	DIVIDE,
	RAISE_POWER,
	EQUAL,
	NOT_EQUAL,
	GREATER,
	LESS,
	GREATER_OR_EQUAL,
	LESS_OR_EQUAL,
	AND,
	OR,
	NOT,
	NUMBER_TO_STRING,
	NUMBER_TO_BOOLEAN,
	STRING_TO_NUMBER,
	STRING_TO_BOOLEAN,
	BOOLEAN_TO_NUMBER,
	BOOLEAN_TO_STRING,
	JUMP_IF_FALSE,
	JUMP_IF_TRUE,
	JUMP,
	SYSTEM_CALL,
	EXIT
};


enum class SystemCall {
	PRINT_NUMBER,
	PRINT_STRING,
	PRINT_BOOLEAN
};

struct Chunk {
	std::vector<uint16_t> bytecode;
	std::vector<Constant> constants;
	size_t variables_count = 0;
};

class BytecodeBuilder {
private:
	Chunk chunk;
    size_t constant_pointer = 0;
	
public:
    size_t get_current_address();
    Chunk get_chunk();
    void allocate_variable_space(size_t size);
    void add_constant(Constant constant);
    void patch(size_t address, size_t value);
    void patch_to_current(size_t address);
	void emit(SystemCall system_call);
	void emit(OperationCode operation);
	void emit(int argument);
};