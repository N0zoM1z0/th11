// Non-runnable context with an independent pathname.
char *__stdcall DuplicatePbgResourcePath(const char *source);

extern "C" char *__stdcall PbgPathProbe(const char *source)
{
    return DuplicatePbgResourcePath(source);
}
