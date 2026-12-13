#include <string_view>

bool apply_option(std::string_view raw, int& target);
bool apply_option(std::string_view raw, bool& target);
bool apply_option(std::string_view raw, std::string_view& target);