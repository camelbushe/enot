#pragma once

#include <string_view>
#include <string>

struct PrinterConfiguration {
    bool show_notes = false;
};

class Printer {
private:
    PrinterConfiguration configuration;
    void print(std::string_view text);

public:
    void error(std::string_view text);
    void warning(std::string_view text);
    void note(std::string_view text);

    Printer(PrinterConfiguration configuration);
};