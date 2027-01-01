#include <cstdlib>

#include "diagnostic_manager.hpp"
#include "printer.hpp"
#include "source_manager.hpp"

std::string DiagnosticManager::create_message(Span span, std::string_view message) {
    size_t column_number = source_manager.get_column_number(span.start);
    size_t line_number = source_manager.get_line_number(span.start);

    int context_start = line_number - before_context;

    if (context_start < 0) {
        printer.warning("Before context is out of range");
        context_start = 0;
    }

    std::string full_message = std::string(message);
    full_message += " in ";
    full_message += span.file_id;
    full_message += ":";
    full_message += std::to_string(line_number + 1);
    full_message += ":";
    full_message += std::to_string(column_number + 1);
    full_message += '\n';

    auto create_line_prefix = [&](size_t number) -> std::string {
        return std::to_string(number + 1) + " | ";
    };
    
    for (int i = context_start; i < line_number; i++) {
        full_message += create_line_prefix(i);
        full_message += source_manager.get_line(i);
        full_message += '\n';
    }   

    std::string line_prefix = create_line_prefix(line_number);
    full_message += line_prefix;
    full_message += source_manager.get_line(line_number);
    full_message += '\n';

    for (int i = 0; i < column_number + line_prefix.length(); i++) {
        full_message += " ";
    }

    for (int i = 0; i < span.end - span.start; i++) {
        full_message += "^";
    }
    
    return full_message;
}

void DiagnosticManager::error(Span span, std::string_view message) {
    add_diagnostic(Severity::ERROR, create_message(span, message));
}

void DiagnosticManager::warning(Span span, std::string_view message) {
    Severity severity = Severity::WARNING;
    if (warn_as_error) {
        severity = Severity::ERROR;
    }

    add_diagnostic(severity, create_message(span, message));
}

size_t DiagnosticManager::calculate_diagnostics(Severity severity) {
    size_t diagnostic_count = 0;

    for (Diagnostic diagnostic : diagnostics) {
        if (diagnostic.severity == severity) {
            diagnostic_count++;
        }
    }

    return diagnostic_count;
}

void DiagnosticManager::add_diagnostic(Severity severity, std::string_view message) {
    diagnostics.push_back({
        severity,
        message
    });

    if (calculate_diagnostics(severity) >= max_severity_count[severity]) {
        emit(severity);
    }
}

void DiagnosticManager::emit(Severity severity) {
    for (Diagnostic diagnostic : diagnostics) {
        if (diagnostic.severity != severity) {
            continue;
        }
        
        switch (diagnostic.severity) {
        case Severity::ERROR:
            printer.error(diagnostic.message);
            std::exit(1);
            break;
        case Severity::WARNING:
            printer.warning(diagnostic.message);
            break;
        }
    }
}

bool DiagnosticManager::check_error() {
    return calculate_diagnostics(Severity::ERROR) != 0;
}

DiagnosticManager::DiagnosticManager(
    SourceManager& source_manager, 
    Printer& printer, 
    DiagnosticManagerConfiguration configuration
) : 
    source_manager(source_manager), 
    printer(printer),
    configuration(configuration) {}