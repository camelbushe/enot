#pragma once

#include <functional>
#include <map>
#include <vector>
#include <optional>

#include "runtime/lexer.hpp"
#include "runtime/nodes/expression.hpp"
#include "runtime/type_system/types.hpp"

enum class OperationKind;
enum class TokenType;


template <typename... Args>
struct Trait {
    TokenType key;
    OperationKind operation_kind;

    std::function<bool(const Args&...)> matches;
    std::function<TypePointer(const Args&...)> resolve;
};

struct ResolvedTrait {
    TypePointer type;
    OperationKind operation_kind;
};

template <typename... Args>
class TraitMap {
private:
    std::map<TokenType, std::vector<Trait<Args...>>> traits;
public:
    void register_trait(Trait<Args...> trait);
    std::optional<ResolvedTrait> resolve(TokenType key, const Args&... args);
};

class TraitRegistry {
public:
    TraitMap<TypePointer> prefix;
    TraitMap<TypePointer, TypePointer> binary;
    TraitRegistry();
};