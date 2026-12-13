#include "runtime/type_system/types.hpp"

Type::Type(TypeKind kind) : kind(kind) {}


std::string_view PrimitiveType::stringify() {
    switch (this->kind) {
    case TypeKind::NUMBER:
        return std::string_view("number");
    case TypeKind::STRING:
        return std::string_view("string");
    case TypeKind::BOOLEAN:
        return std::string_view("boolean");
    }
}

PrimitiveType::PrimitiveType(TypeKind kind) : Type(kind) {}