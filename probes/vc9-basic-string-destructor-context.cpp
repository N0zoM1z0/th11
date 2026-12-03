#include <string>

extern template std::basic_string<char>::~basic_string();

// A normal-COFF caller preserves the string destructor's public thiscall ABI.
extern "C" void __cdecl EndVc9StringLifetime(std::string *text)
{
    text->~basic_string();
}
