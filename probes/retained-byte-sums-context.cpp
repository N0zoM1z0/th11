unsigned char __stdcall SumRetainedBytes(const unsigned char *, int);

extern "C" unsigned int __stdcall RetainedByteSumsProbe(const unsigned char *data, int length, int)
{
    return SumRetainedBytes(data, length);
}
