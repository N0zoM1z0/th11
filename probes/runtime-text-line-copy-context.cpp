const unsigned char *__stdcall CopyRuntimeTextLine(const unsigned char *source,
    unsigned char *destination, unsigned int capacity);

extern "C" const unsigned char *__stdcall RuntimeTextLineCopyProbe(
    const unsigned char *source, unsigned char *destination, unsigned int capacity)
{
    return CopyRuntimeTextLine(source, destination, capacity);
}
