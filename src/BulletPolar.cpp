struct BulletPolarVector
{
    float x, y;
    void SetPolar(float angle, float speed);
};

// The bullet owners share this XY helper at 0x40B9D0; Z is untouched.
// The native 30-byte body is inline x87 assembly: ECX is homed and reloaded
// for `mov eax, this`, followed by one FSINCOS for both components.
void BulletPolarVector::SetPolar(float angle, float speed)
{
    __asm
    {
        mov eax, this
        fld angle
        fsincos
        fmul speed
        fstp dword ptr [eax]
        fmul speed
        fstp dword ptr [eax + 4]
    }
}
