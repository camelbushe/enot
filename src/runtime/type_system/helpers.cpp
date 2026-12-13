#include <memory>

#include "runtime/type_system/types.hpp"

bool compare_types(TypePointer a, TypePointer b) {
    if (a->kind != b->kind) {
        return false;
    }

    switch (a->kind) {
    case TypeKind::NUMBER:
    case TypeKind::STRING:
    case TypeKind::BOOLEAN:
        return a->kind == b->kind;
    default:
        return false;
    }
}