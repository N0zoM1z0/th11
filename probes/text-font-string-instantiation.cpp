#include <string>

// Emit the actual length-taking VC9 STL member in normal COFF.
template std::string &std::basic_string<char>::assign(const char *, std::string::size_type);
