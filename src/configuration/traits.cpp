#include <charconv>
#include <string_view>
#include <string>
#include <system_error>

#include "configuration/traits.hpp"

bool apply_option(std::string_view raw, int& target) {
    auto check = [&]() -> bool {
        if (raw.empty()) {
            return false;
        }

        int value;
        auto [ptr, ec] = std::from_chars(
            raw.data(),
            raw.data() + raw.size(),
            value
        );

        return ec == std::errc() && ptr == raw.data() + raw.size();
    };
    
    if (!check()) {
        return false;
    }
    
    target = std::stoi(
        std::string(raw)
    );

    return true;
}

bool apply_option(std::string_view raw, bool& target) {
    auto check = [&]() -> bool {
        if (raw.size() == 0 || raw == "false") {
            return true;
        }

        return false;
    };

    if (!check()) {
        return false;
    }

    if (raw == "false") {
        target = false;
    }

    target = true;

    return true;
}

bool apply_option(std::string_view raw, std::string_view& target) {
    target = raw;
    return true;
}