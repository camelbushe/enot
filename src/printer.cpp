#include <iostream>
#include <string>

#include "printer.hpp"

void Printer::print(std::string_view text) {
    std::cout << text << '\n';
}

void Printer::error(std::string_view text) {
    print("\033[31m[ERROR]: \033[0m" + std::string(text));
}

void Printer::warning(std::string_view text) {
    print("\033[33m[WARNING]: \033[0m" + std::string(text));
}

void Printer::note(std::string_view text) {
    if (!configuration.show_notes) {
        return;
    }
    print("[NOTE]: " + std::string(text));
}

Printer::Printer(PrinterConfiguration configuration) : 
    configuration(configuration) {}