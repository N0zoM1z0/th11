int __stdcall RuntimeWindowClassExists(const char *className);

extern "C" int __stdcall RuntimeWindowClassQueryProbe(const char *className)
{
    return RuntimeWindowClassExists(className);
}
