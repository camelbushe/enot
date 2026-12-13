#pragma once

#include <stddef.h>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>
#include <utility>

#include "printer.hpp"
#include "source_manager.hpp"

class Printer;
class SourceManager;
struct Span;


struct DiagnosticManagerConfiguration {
    bool warn_as_error = false;
    int before_context = 2;
    int max_error_count = 1;
    int max_warning_count = 1;
};

enum class Severity {
    ERROR,
    WARNING,
};

struct Diagnostic {
    Severity severity;
    std::string_view message;
};

class DiagnosticManager {
private:
    const DiagnosticManagerConfiguration configuration;
    Printer& printer;
    SourceManager& source_manager;
    std::vector<Diagnostic> diagnostics;

    bool warn_as_error = configuration.warn_as_error;
    size_t before_context = configuration.before_context;

    std::unordered_map<Severity, int> max_severity_count = {
        {Severity::WARNING, configuration.max_warning_count},
        {Severity::ERROR, configuration.max_error_count},
    };

    size_t calculate_diagnostics(Severity severity);
    std::string create_message(Span span, std::string_view message);

public:
    void error(Span span, std::string_view message);
    void warning(Span span, std::string_view message);
    void add_diagnostic(Severity severity, std::string_view message);
    void emit(Severity severity);
    bool check_error();

    DiagnosticManager(
        SourceManager& source_manager, 
        Printer& printer, 
        DiagnosticManagerConfiguration configuration = {}
    );
};