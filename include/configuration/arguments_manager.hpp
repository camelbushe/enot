#pragma once

#include "configuration/traits.hpp"
#include "configuration/configuration.hpp"
#include <stddef.h>
#include <unordered_map>
#include <string_view>
#include <vector>
#include <functional>
#include <stdexcept>
#include <string>
#include <utility>

using Setter = std::function<void(Configuration&, std::string_view)>;

template <typename T>
using TypedSetter = void(*)(Configuration&, T);

struct ParseResult {
    std::vector<std::string_view> positionals;
    std::unordered_map<std::string_view, std::string_view> options;
};

class ArgumentsManager {
private:
    size_t required_count;
    std::vector<Setter> positionals;
    std::unordered_map<std::string_view, Setter> options;

    void set_required_count(size_t count);

    template <typename T>
    void add_positional(
        std::string_view name, 
        TypedSetter<T> typed_setter
    );
    
    template <typename T>
    void add_option(
        std::string_view name,
        std::vector<std::string_view> aliases,
        TypedSetter<T> typed_setter
    );

    template <typename T>
    Setter create_setter(
        TypedSetter<T> typed_setter, 
        std::string_view argument_name
    );

    void add_positionals();
    void add_options();

public:
    ParseResult parse(int argc, char* argv[]);
    void set(Configuration& options, const ParseResult& result);

    ArgumentsManager();
};


template <typename T>
Setter ArgumentsManager::create_setter(
    TypedSetter<T> typed_setter, 
    std::string_view argument_name
) {
    return [typed_setter = std::move(typed_setter), argument_name](
        Configuration& configuration, 
        std::string_view raw
    ) {
        T value;

        std::string error_message = "Argument '";
        error_message += argument_name;
        error_message += "' has invalid value ";
        error_message += raw;

        if (!apply_option(raw, value)) {
            throw std::runtime_error(error_message);
        }

        typed_setter(configuration, value);
    };
}

template <typename T>
void ArgumentsManager::add_positional(
    std::string_view name,
    TypedSetter<T> typed_setter
) {
    std::string formatted_name = "<";
    formatted_name += name;
    formatted_name += ">";

    positionals.push_back(
        create_setter(typed_setter, formatted_name)
    );
}

template <typename T>
void ArgumentsManager::add_option(
    std::string_view name,
    std::vector<std::string_view> aliases,
    TypedSetter<T> typed_setter
) {
    Setter setter = create_setter(typed_setter, name);

    options[name] = setter;
    for (const auto& alias : aliases) {
        options[alias] = setter;
    }
}