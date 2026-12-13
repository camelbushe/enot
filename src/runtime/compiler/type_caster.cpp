#include "runtime/compiler/type_caster.hpp"

#include <memory>

class BytecodeBuilder;

void TypeCaster::register_handler(ConvertionKey key, Handler handler) {
    handlers[key] = handler;
}

void TypeCaster::resolve(TypePointer a, TypePointer b) {
    if (a->kind == b->kind) {
        return;
    }

    ConvertionKey key = {a->kind, b->kind};
    handlers[key](builder, a, b);
}

TypeCaster::TypeCaster(BytecodeBuilder& builder) : builder(builder) {}