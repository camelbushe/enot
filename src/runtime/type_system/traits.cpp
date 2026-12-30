#include <memory>
#include <utility>

#include "runtime/type_system/traits.hpp"
#include "runtime/lexer.hpp"
#include "runtime/nodes/expression.hpp"

template <typename... Args>
void TraitMap<Args...>::register_trait(Trait<Args...> trait) {
    traits[trait.key].push_back(std::move(trait));
}

template <typename... Args>
std::optional<ResolvedTrait> TraitMap<Args...>::resolve(
    TokenType key, 
    const Args&... args
) {
    if (!traits.contains(key)) {
        return std::nullopt;
    }
    
    for (auto trait : traits[key]) {
        if (trait.matches(args...)) {
            return ResolvedTrait{trait.resolve(args...), trait.operation_kind};
        }
    }

    return std::nullopt;
}

TraitRegistry::TraitRegistry() {
    prefix.register_trait({
        TokenType::OPERATOR_NOT,
        OperationKind::LOGICAL_NOT,
        [](const TypePointer& a) {
            return a->kind == TypeKind::BOOLEAN;
        },
        [](const TypePointer& a) {
            return std::make_shared<PrimitiveType>(TypeKind::BOOLEAN);
        }
    });
    prefix.register_trait({
        TokenType::OPERATOR_MINUS,
        OperationKind::NEGATION,
        [](const TypePointer& a) {
            return a->kind == TypeKind::NUMBER;
        },
        [](const TypePointer& a) {
            return std::make_shared<PrimitiveType>(TypeKind::NUMBER);
        }
    });

    binary.register_trait({
        TokenType::OPERATOR_PLUS,
        OperationKind::ADD,
        [](const TypePointer& a, const TypePointer b) {
            return a->kind == TypeKind::NUMBER && b->kind == TypeKind::NUMBER;
        },
        [](const TypePointer& a, const TypePointer b) {
            return std::make_shared<PrimitiveType>(TypeKind::NUMBER);
        }
    });
    
    binary.register_trait(
        {
            TokenType::OPERATOR_PLUS,
            OperationKind::CONCATENATE,
            [](const TypePointer& a, const TypePointer b) {
                return a->kind == TypeKind::STRING && b->kind == TypeKind::STRING;
            },
            [](const TypePointer& a, const TypePointer b) {
                return std::make_shared<PrimitiveType>(TypeKind::STRING);
            }
        }
    );
    binary.register_trait(
        {
            TokenType::OPERATOR_MINUS,
            OperationKind::SUBSTRUCT,
            [](const TypePointer& a, const TypePointer b) {
                return a->kind == TypeKind::NUMBER && b->kind == TypeKind::NUMBER;
            },
            [](const TypePointer& a, const TypePointer b) {
                return std::make_shared<PrimitiveType>(TypeKind::NUMBER);
            }
        }
    );
    binary.register_trait(
        {
            TokenType::OPERATOR_MULTIPLY,
            OperationKind::MULTIPLY,
            [](const TypePointer& a, const TypePointer b) {
                return a->kind == TypeKind::NUMBER && b->kind == TypeKind::NUMBER;
            },
            [](const TypePointer& a, const TypePointer b) {
                return std::make_shared<PrimitiveType>(TypeKind::NUMBER);
            }
        }
    );
    binary.register_trait(
        {
            TokenType::OPERATOR_MULTIPLY,
            OperationKind::MULTIPLY_STRING,
            [](const TypePointer& a, const TypePointer b) {
                return a->kind == TypeKind::STRING && b->kind == TypeKind::NUMBER;
            },
            [](const TypePointer& a, const TypePointer b) {
                return std::make_shared<PrimitiveType>(TypeKind::STRING);
            }
        }
    );
    binary.register_trait(
        {
            TokenType::OPERATOR_DIVIDE,
            OperationKind::DIVIDE,
            [](const TypePointer& a, const TypePointer b) {
                return a->kind == TypeKind::NUMBER && b->kind == TypeKind::NUMBER;
            },
            [](const TypePointer& a, const TypePointer b) {
                return std::make_shared<PrimitiveType>(TypeKind::NUMBER);
            }
        }
    );
    binary.register_trait(
        {
            TokenType::OPERATOR_POWER,
            OperationKind::RAISE_POWER,
            [](const TypePointer& a, const TypePointer b) {
                return a->kind == TypeKind::NUMBER && b->kind == TypeKind::NUMBER;
            },
            [](const TypePointer& a, const TypePointer b) {
                return std::make_shared<PrimitiveType>(TypeKind::NUMBER);
            }
        }
    );
    binary.register_trait({
        TokenType::OPERATOR_IS,
        OperationKind::EQUAL,
        [](const TypePointer& a, const TypePointer b) {
            return a->kind == b->kind;
        },
        [](const TypePointer& a, const TypePointer b) {
            return std::make_shared<PrimitiveType>(TypeKind::BOOLEAN);
        }
    });
    binary.register_trait({
        TokenType::OPERATOR_NOT_EQUAL,
        OperationKind::NOT_EQUAL,
        [](const TypePointer& a, const TypePointer b) {
            return a->kind == b->kind;
        },
        [](const TypePointer& a, const TypePointer b) {
            return std::make_shared<PrimitiveType>(TypeKind::BOOLEAN);
        }
    });
    binary.register_trait({
        TokenType::OPERATOR_GREATER,
        OperationKind::GREATER,
        [](const TypePointer& a, const TypePointer b) {
            return a->kind == TypeKind::NUMBER && b->kind == TypeKind::NUMBER;
        },
        [](const TypePointer& a, const TypePointer b) {
            return std::make_shared<PrimitiveType>(TypeKind::BOOLEAN);
        }
    });
    binary.register_trait({
        TokenType::OPERATOR_LESS,
        OperationKind::LESS,
        [](const TypePointer& a, const TypePointer b) {
            return a->kind == TypeKind::NUMBER && b->kind == TypeKind::NUMBER;
        },
        [](const TypePointer& a, const TypePointer b) {
            return std::make_shared<PrimitiveType>(TypeKind::BOOLEAN);
        }
    });
    binary.register_trait({
        TokenType::OPERATOR_GREATER_OR_EQUAL,
        OperationKind::GREATER_OR_EQUAL,
        [](const TypePointer& a, const TypePointer b) {
            return a->kind == TypeKind::NUMBER && b->kind == TypeKind::NUMBER;
        },
        [](const TypePointer& a, const TypePointer b) {
            return std::make_shared<PrimitiveType>(TypeKind::BOOLEAN);
        }
    });
    binary.register_trait({
        TokenType::OPERATOR_LESS_OR_EQUAL,
        OperationKind::LESS_OR_EQUAL,
        [](const TypePointer& a, const TypePointer b) {
            return a->kind == TypeKind::NUMBER && b->kind == TypeKind::NUMBER;
        },
        [](const TypePointer& a, const TypePointer b) {
            return std::make_shared<PrimitiveType>(TypeKind::BOOLEAN);
        }
    });
    binary.register_trait({
        TokenType::OPERATOR_AND,
        OperationKind::LOGICAL_AND,
        [](const TypePointer& a, const TypePointer b) {
            return a->kind == TypeKind::BOOLEAN && b->kind == TypeKind::BOOLEAN;
        },
        [](const TypePointer& a, const TypePointer b) {
            return std::make_shared<PrimitiveType>(TypeKind::BOOLEAN);
        }
    });
    binary.register_trait({
        TokenType::OPERATOR_OR,
        OperationKind::LOGICAL_OR,
        [](const TypePointer& a, const TypePointer b) {
            return a->kind == TypeKind::BOOLEAN && b->kind == TypeKind::BOOLEAN;
        },
        [](const TypePointer& a, const TypePointer b) {
            return std::make_shared<PrimitiveType>(TypeKind::BOOLEAN);
        }
    });
    binary.register_trait({
        TokenType::OPERATOR_IMPLICATION,
        OperationKind::IMPLICATION,
        [](const TypePointer& a, const TypePointer b) {
            return a->kind == TypeKind::BOOLEAN && b->kind == TypeKind::BOOLEAN;
        },
        [](const TypePointer& a, const TypePointer b) {
            return std::make_shared<PrimitiveType>(TypeKind::BOOLEAN);
        }
    });
}

template class TraitMap<TypePointer>;
template class TraitMap<TypePointer, TypePointer>;
