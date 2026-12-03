#include <string>

struct Vc9CharacterTraitsEntries
{
    size_t (__cdecl *length)(const char *);
    char *(__cdecl *move)(char *, size_t, const char *, size_t);
};

// Expose the VC9 header implementations through their ordinary callback ABI.
extern "C" const Vc9CharacterTraitsEntries * __cdecl Vc9CharacterTraitsProbe()
{
    static const Vc9CharacterTraitsEntries entries = {
        &std::char_traits<char>::length,
        &std::char_traits<char>::_Move_s,
    };
    return &entries;
}
