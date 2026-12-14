char *__stdcall AdvanceRetainedAlignedString(char **);
unsigned int __fastcall SumRetainedRecordFirstBytes(const unsigned char *, int);
extern "C" unsigned int __stdcall RetainedAlignedByteAccessProbe(char **cursor,
    const unsigned char *data, int length, int operation)
{
    if (operation) return reinterpret_cast<unsigned int>(AdvanceRetainedAlignedString(cursor));
    return SumRetainedRecordFirstBytes(data, length);
}
