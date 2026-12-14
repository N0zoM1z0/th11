// Independently retained byte-accumulation helpers. The even-stride
// variant ignores the odd trailing byte of an incomplete pair.
unsigned char __stdcall SumRetainedBytes(const unsigned char *data, int length)
{
    unsigned char sum = 0;
    for (; length; --length, ++data)
        sum += *data;
    return sum;
}

unsigned short __fastcall SumRetainedEvenBytes(const unsigned char *data, int length)
{
    int odd = length & 1;
    length -= odd;
    unsigned short sum = 0;
    for (int count = length; count > 0; count -= 2, data += 2)
        sum = static_cast<unsigned char>(sum + *data);
    return sum;
}
