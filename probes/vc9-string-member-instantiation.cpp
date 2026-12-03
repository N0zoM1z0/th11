#include <string>

// Emit the actual VC9 assignment and erase members for the two proof contexts.
template std::string &std::basic_string<char>::assign(const char *, std::string::size_type);
template std::string &std::basic_string<char>::assign(const std::string &, std::string::size_type, std::string::size_type);
template std::string &std::basic_string<char>::erase(std::string::size_type, std::string::size_type);
