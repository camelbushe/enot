#pragma once

#include <string_view>
#include <memory>

enum class TokenType;

enum class TypeKind {
    NUMBER,
    STRING,
    BOOLEAN,
    ARRAY,
    FUNCTION
};


struct Type;

using TypePointer = std::shared_ptr<Type>;

struct Type {
    TypeKind kind;

    virtual std::string_view stringify() = 0;

    Type(TypeKind kind);
};

struct PrimitiveType : Type {
    std::string_view stringify();

    PrimitiveType(TypeKind kind);
};