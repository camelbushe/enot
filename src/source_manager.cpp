#include "source_manager.hpp"

#include <algorithm>
#include <string_view>
#include <fstream>
#include <cstdlib>

#include "printer.hpp"

Span Span::merge(const Span& a, const Span& b) {
    return Span{
        std::min(a.start, b.start),
        std::max(a.end, b.end),
        a.file_id
    };
}

std::string SourceManager::get_line(size_t line_number) {
    size_t current_line_number = 0;
    size_t start = 0;

    while (current_line_number < line_number) {
        start = source.code.find('\n', start) + 1;
        current_line_number++;
    }

    size_t end = source.code.find('\n', start);

    return source.code.substr(start, end - start);
}


size_t SourceManager::get_line_number(size_t position) {
    return std::count(source.code.begin(), source.code.begin() + position, '\n');
}

size_t SourceManager::get_column_number(size_t position) {
    if (position == 0) return 0;
    size_t last_new_line = source.code.rfind('\n', position - 1);
    
    return last_new_line == std::string_view::npos ? 
        position : position - last_new_line - 1;
}

size_t SourceManager::get_line_count() {
    return std::count(source.code.begin(), source.code.end(), '\n');
}

void SourceManager::load(std::string_view path) {
    if (!path.ends_with(".enot")) {
        printer.error("Invalid file extension");
        std::exit(1);
    }

    std::ifstream file{std::string(path)};

    if (!file.is_open()) {
        printer.error("Не удалось открыть файл");
        std::exit(1);
    }

    std::string line;
    while (std::getline(file, line)) {
        source.code += line + '\n';
    }

    source.file_id = path;

    file.close();
}

const Source& SourceManager::get_source() const {
    return source;
}

SourceManager::SourceManager(Printer& printer) : printer(printer) {}