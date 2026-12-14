// Independent retained update of the same value cell used by
// AddSecondaryPlayerValue. The lower limit is distinct from its maximum.
extern int g_SecondaryPlayerValue, g_SecondaryPlayerValueMinimum;

void __cdecl DecreaseRetainedPlayerValue()
{
    g_SecondaryPlayerValue -= 10000000;
    if (g_SecondaryPlayerValue < g_SecondaryPlayerValueMinimum)
        g_SecondaryPlayerValue = g_SecondaryPlayerValueMinimum;
}
