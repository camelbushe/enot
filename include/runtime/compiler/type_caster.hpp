#pragma once

#include <compare>
#include <functional>
#include <map>
#include <utility>

#include "functional"
#include "map"
#include "runtime/type_system/types.hpp"
#include "bytecode_builder.hpp"

struct ConvertionKey {
    TypeKind initial_type;
    TypeKind target_type;
    auto operator<=>(const ConvertionKey&) const = default;
};

using Handler = std::function<void(
    BytecodeBuilder&, 
    TypePointer, 
    TypePointer
)>;

class TypeCaster {
private:
    BytecodeBuilder& builder;
    std::map<ConvertionKey, Handler> handlers;
public:
    void register_handler(ConvertionKey key, Handler handler);
    void resolve(TypePointer a, TypePointer b);

    TypeCaster(BytecodeBuilder& builder);
};