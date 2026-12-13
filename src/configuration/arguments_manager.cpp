#include "configuration/arguments_manager.hpp"
#include "configuration/configuration.hpp"
#include "diagnostic_manager.hpp"
#include "printer.hpp"
#include "runtime/virtual_machine.hpp"

void ArgumentsManager::set_required_count(size_t count) {
    required_count = count;
}

void ArgumentsManager::add_positionals() {
    add_positional<std::string_view>(
        "path",
        [](Configuration& configuration, std::string_view value) {
            configuration.path = value;
        }
    );
}

void ArgumentsManager::add_options() {
    add_option<bool>(
        "--verbose",
        {"-v", "-n"},
        [](Configuration& configuration, bool value) {
            configuration.printer.show_notes = value;
        }
        
    );
    add_option<bool>(
        "--warn-as-error",
        {"-we"},
        [](Configuration& configuration, bool value) {
            configuration.diagnostic_manager.warn_as_error = value;
        }
        
    );
    add_option<int>(
        "--before-context",
        {"-b"},
        [](Configuration& configuration, int value) {
            configuration.diagnostic_manager.before_context = value;
        }
    );
    add_option<bool>(
        "--show-execution",
        {"-se"},
        [](Configuration& configuration, bool value) {
            configuration.virtual_machine.show_execution = value;
        }
    );
}

ParseResult ArgumentsManager::parse(int argc, char* argv[]) {
    ParseResult result = {{}};

    std::string_view argument_name;
    std::string_view argument_value;

    for (int i = 1; i < argc; i++) {
        std::string_view argument(argv[i]);

        if (argument[0] != '-') {
            result.positionals.push_back(argument);
            continue;
        }
        
        auto separator = argument.find('=');

        if (separator == std::string_view::npos) {
            argument_name = argument;
            argument_value = "";
        } else {
            argument_name = argument.substr(0, separator);
            argument_value = argument.substr(separator + 1);
        }

        result.options[argument_name] = argument_value;
    }

    return result;
}

void ArgumentsManager::set(
    Configuration& configuration,
    const ParseResult& result
) {
    if (result.positionals.size() < required_count) {
        throw std::runtime_error("Required positional arguments are missing");
    }

    if (result.positionals.size() > positionals.size()) {
        throw std::runtime_error("Too many positional arguments");
    }

    for (int i = 0; i < result.positionals.size(); i++) {
        positionals[i](configuration, result.positionals[i]);
    }

    for (const auto& [name, value] : result.options) {
        if (!options.contains(name)) {
            std::string error_message = "Unknown '";
            error_message += name;
            error_message += "' argument";

            throw std::runtime_error(error_message);
        }

        options[name](configuration, value);
    }
}

ArgumentsManager::ArgumentsManager() {
    add_positionals();
    add_options();
    set_required_count(1);
}