
// The dispatcher and the host bullet/circular-sampling callbacks share
// this two-float member.
struct SecondaryHostBulletPolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

// 0x4197B0: shared by the dispatcher and the host bullet callbacks.
// The native 30-byte body is inline x87 assembly: ECX is homed and reloaded
// for `mov eax, this`, followed by one FSINCOS for both components.
void SecondaryHostBulletPolarVector::SetPolar(float angle, float magnitude)
{
    __asm
    {
        mov eax, this
        fld angle
        fsincos
        fmul magnitude
        fstp dword ptr [eax]
        fmul magnitude
        fstp dword ptr [eax + 4]
    }
}
