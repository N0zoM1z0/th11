#include <string>

extern template std::string &std::basic_string<char>::assign(const char *, std::string::size_type);
extern template std::string &std::basic_string<char>::assign(const std::string &, std::string::size_type, std::string::size_type);
extern template std::string &std::basic_string<char>::erase(std::string::size_type, std::string::size_type);

// Call each member with its public VC9 thiscall ABI from normal COFF.
extern "C" std::string *__stdcall Vc9StringOperationsProbe(std::string *destination,
    const char *text, const std::string *source, std::string::size_type offset,
    std::string::size_type count)
{
    if (source) destination->assign(*source, offset, count);
    else if (text) destination->assign(text, count);
    else destination->erase(offset, count);
    return destination;
}
