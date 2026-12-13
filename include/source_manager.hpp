#pragma once

#include <cstddef>
#include <string_view>
#include <string>
#include <vector>

#include "printer.hpp"

class Printer;

struct Source {
    std::string file_id;
    std::string code;
};

struct Span {
	size_t start;
	size_t end;
    std::string file_id;

    static Span merge(const Span& a, const Span& b);
};


class SourceManager {
private:
    Printer& printer;
    Source source;

public:
    std::string get_line(size_t line_number);
    size_t get_line_number(size_t position);
    size_t get_column_number(size_t position);
    size_t get_line_count();

    const Source& get_source() const;

    void load(std::string_view path);

    SourceManager(Printer& printer);
};