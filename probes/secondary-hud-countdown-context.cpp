void __stdcall SetSecondaryHudCountdown(int seconds, int hundredths);

extern "C" void __stdcall SecondaryHudCountdownProbe(int seconds, int hundredths)
{
    SetSecondaryHudCountdown(seconds, hundredths);
}
