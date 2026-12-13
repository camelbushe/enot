#pragma once

#include "printer.hpp"
#include "diagnostic_manager.hpp"
#include "runtime/virtual_machine.hpp"

#include <string_view>

struct Configuration {
    std::string_view path;
    PrinterConfiguration printer;
    DiagnosticManagerConfiguration diagnostic_manager;
    VirtualMachineConfiguration virtual_machine;
};